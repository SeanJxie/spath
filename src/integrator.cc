#include "integrator.hh"
#include "renderer.hh" // For Renderer_profile

// DEPRECATED
Vec3 Path_integrator::li_recursive(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const {
    // This is a very intuitive approach, since the rendering equation is recursive itself. That is,
    // to know the current L_i(ray), we need to know the next L_i(next_ray), since it's used in the intgral term
    // of the rendering equation 

    if (depth >= m_max_bounces) {
        return VEC3_ZERO;
    }

    Shape_intersection x;

    if (!scene.intersect(ray, x)) {
        // RTIOW style skybox, where we return a sky colour based on y coordiante of the 
        // ray direction to generate a white to blue gradient
        // double blue_weight = 0.5 * (ray.direction.y + 1.0);
        // return Vec3{0.5, 0.7, 1.0} * blue_weight + Vec3{1.0, 1.0, 1.0} * (1.0 - blue_weight);
        return VEC3_ZERO;
    }

    // Ray has hit, and intersection is populated
    Vec3 direct_radiance = VEC3_ZERO;
    Vec3 indirect_radiance = VEC3_ZERO;
    bool hit_light = false;

    if (m_use_nee && scene.m_num_lights > 0) {

        // Choose light
        const Shape* light = scene.random_light(sampler.get_1d());
        Surface_sample y = light->sample_surface(sampler.get_2d());
        
        Ray shadow_ray = x.cast_ray_towards(y.point);

        if (shadow_ray.direction.dot(y.normal) < 0.0) {

            Shape_intersection shadow_ray_intersection;
            if (scene.intersect(shadow_ray, shadow_ray_intersection)) {
                // Check for obstruction
                if (shadow_ray_intersection.point.approx(y.point)) {
                    hit_light = true;

                    // When we sample a light, our Shape instance returns the probability density function (PDF), 
                    // evaluated for the sampled point, with respect to the instance's (world space) surface area
                    //
                    // We combine this continous PDF with the discrete probability mass function (PMF) that the light itself 
                    // was chosen (1/N, for N lights in the scene), to form a joint probability
                    //
                    // Intuitively (I'm itching to show this is mathematically legal, but I've forgotten all my measure theory...) 
                    // it makes sense to just think of these as usual everyday "probabilities": 
                    // 
                    // If we have N lights in the scene, the chance that we select any one uniformly will be 1/N
                    // If we choose a point x on a light S, the "chance" we choose x will be 1/surface_area(S)
                    //
                    // Then the JOINT PDF is
                    //
                    //     P( "chose light S" AND "chose point x" ) = (1/N) * (1/surface_area(S))
                    //
                    // and, since that's the PDF of choosing our light sample, this is the PDF we use
                    // in the direct light Monte Carlo estimator right after this.
                   
                    double pdf = (1.0 / scene.m_num_lights) * y.pdf;

                    // HOWEVER, this PDF is expressed in terms of surface area density. We convert to solid angle density

                    pdf = pdf * (y.point - x.point).length_squared()
                              / (y.normal.dot(shadow_ray.direction.neg()));

                    Vec3 le = light->m_material->emitted();
                    Vec3 value = x.bsdf_value(ray.direction.neg(), shadow_ray.direction);

                    // Angle between surface normal and light direction
                    double cos_theta_x = std::max(0.0, x.normal.dot(shadow_ray.direction));
                    
                    // Now we construct the Monte Carlo estimator for direct lighting
                    direct_radiance = le * value * (cos_theta_x / pdf);
                }
            }
        }
    }

    // We multiply ray.direction * -1.0 since bsdf.sample would expect an outgoing radiance direction
    Bsdf_sample sample = x.sample(ray.direction * -1.0, sampler.get_2d());

    // Spawn the ray slightly above the surface to avoid intersecting with the surface again
    Ray next_ray{x.point + x.normal * RAY_OFFSET, sample.wi};

    // Evaluate the rendering equation!

    // L_i
    Vec3 next_incoming_radiance = li_recursive(next_ray, scene, sampler, depth + 1);

    // |n * w_i|
    double cosine_theta = std::max(0.0, x.normal.dot(sample.wi));

    // The integral     f_r(x, w_i, w_o)    L_i(x, w_i)              |n * w_i| / p(w_i)
    indirect_radiance = sample.value * next_incoming_radiance * (cosine_theta / sample.pdf);

    // The L_e term before the integral
    Vec3 emitted_radiance = VEC3_ZERO;
    if (!m_use_nee || depth == 0) {
        emitted_radiance = x.emitted();
    }

    return emitted_radiance + direct_radiance + indirect_radiance;
}
 
Vec3 Path_integrator::li_iterative(
    const Ray& ray, const Scene& scene, Sampler& sampler, Renderer_profile& profile) const {
    // Iterative approach is a little different, since we don't have the ability to 
    // recursively query the L_i of the next ray. Should be a little faster though, and 
    // easier to port to the GPU
    //
    // The conventional solution to this is to keep a "throughput" scale factor
    // usually called beta that evolves as the ray bounces. When we hit a light
    // that beta is used to scale the emitted radiance of the light so that
    // the contribution of each previous bounce is represented

    Ray r = ray; // value copy of ray to be modified each iteration

    Vec3 accum = VEC3_ZERO; // accumulated radiance (the output)
    Vec3 beta = VEC3_ONE;   // accumulated throughput
    bool previous_bounce_is_delta = false;

    // For BSDF estimator
    Bsdf_sample bsdf;
    Vec3 f;           // value of the bsdf
    Vec3 wi;          // direction of incoming light, but since we trace backwards, the direction of the bounced ray
    double pdf;       // PDF of our sampled wi
    double cos_theta; // cosine of the ray angle between surface and sampled bounce ray

    // For NEE direct light estimator
    const Shape* light;
    double inv_num_lights = 1.0 / scene.m_num_lights;
    Ray r_shadow;
    double dist;
    Vec3 f_nee;
    Vec3 le;
    double cos_theta_light;
    double cos_theta_surface;
    
    double previous_bsdf_pdf;
    Vec3 previous_position;
    
    for (int depth = 0; depth < m_max_bounces; ++depth) {
        Shape_intersection x;

        // Check for intersection with the scene
        if (!scene.intersect(r, x)) {
            // Didn't hit, so end of the current rays life
            if (m_use_basic_environment_light) {
                double t = std::clamp(r.direction.y, 0.0, 1.0);
                Vec3 sky = Vec3{1, 1, 1} * (1.0 - t) + Vec3{0.5, 0.7, 1.0} * t;
                accum = accum + beta * sky * 0.5;
            }
            break;
        }

        ++profile.total_ray_intersections;

        // Registered a hit!

        // Next event estimation in the case that the scene has lights
        // 
        // We directly sample a light instead of relying on the BSDF sample
        // to do so by chance
        //
        // We also don't do NEE on delta distributions since incoming rays
        // only can ever bounce in one way (i.e. reflect perfectly)
        if (m_use_nee && scene.m_num_lights > 0 && !x.get_material()->only_delta) {

            // Pick a random light, sample it, then cast a ray 
            // from the current intersection to that sampled point
            
            if (scene.m_num_lights == 1) {
                light = scene.m_shapes[scene.m_light_indeces[0]].get();
            } else {
                light = scene.random_light(sampler.get_1d());
            }
            
            Solid_angle_sample a = light->sample_solid_angle_world(x.point, sampler.get_2d());
            r_shadow = Ray{x.point + x.normal * RAY_OFFSET, a.direction};

            dist = a.dist;

            cos_theta_surface = x.normal.dot(r_shadow.direction);
            //cos_theta_light   = y.normal.dot(r_shadow.direction.neg());
            double t_light;
            if (cos_theta_surface > 0.0 && /*cos_theta_light > 0.0 &&*/ a.pdf > 0.0 && light->intersect_t(r_shadow, t_light)) {

                // Check that the shadow ray is not blocked (occluded) by the 
                // scene by checking for intersection within the distance from
                // the shadow ray origin to the sampled light point
                if (!scene.occluded(r_shadow, t_light - RAY_OFFSET)) {

                    double pdf_light = inv_num_lights * a.pdf;

                    // pdf_light is expressed in terms of surface area density
                    // We convert to solid angle density
                    //pdf_light = pdf_light * dist * dist / cos_theta_light;

                    le = light->get_material()->emitted();
                    f_nee = x.bsdf_value(r.direction.neg(), r_shadow.direction);
                    
                    double bsdf_pdf_nee = x.bsdf_pdf(r.direction.neg(), r_shadow.direction);

                    // Now we construct the Monte Carlo estimator for direct lighting
                    // and accumulate the light                                           MIS weight
                    accum = accum + beta * le * f_nee * (cos_theta_surface / pdf_light) * power_heuristic(pdf_light, bsdf_pdf_nee);
                }
            }
        }


        // Technically, for a purely emissive surface, we can terminate this ray
        // path here. However, I'd still like lights to be able to reflect 
        // other sources of lights themselves. Although usually negligible,
        // it does apperently happen in real life (like how a dim incandecent light 
        // can reflect the light of another strong light source)

        if (!x.emitted().approx(VEC3_ZERO)) {
            double mis_weight = 1.0;
            if (m_use_nee && depth > 0 && !previous_bounce_is_delta) {
                double pdf_light = inv_num_lights * x.get_shape()->pdf_solid_angle_world(previous_position, r.direction);
                mis_weight = power_heuristic(previous_bsdf_pdf, pdf_light);            
            }

            accum = accum + beta * x.emitted() * mis_weight;
        }
        
        // Assemble the data we need to assemble the Monte Carlo estimate
        // of the integral in the rendering equation
        bsdf      = x.sample(r.direction.neg(), sampler.get_2d());
        f         = bsdf.value;
        pdf       = bsdf.pdf;
        wi        = bsdf.wi;
        cos_theta = std::abs(x.normal.dot(bsdf.wi)); // don't want negative since it means wi may point into geometry

        // Skip invalid pdfs
        if (pdf <= 0.0) {
            break;
        }

        // Update beta with the "Monte Carlo weighting" of this bounce
        beta = beta * f * (cos_theta / pdf);

        // Throughput is zero, so all future contributions vanish
        // We can end the path here
        if (beta.approx(VEC3_ZERO)) {
            break;
        }

        previous_bounce_is_delta = bsdf.uses_delta_distribution;
        previous_bsdf_pdf = bsdf.pdf;
        previous_position = x.point;

        // Start the ray slightly forward do avoid intersection with current surface
        r.origin = x.point + wi * RAY_OFFSET;
        r.direction = wi;
    }

    return accum;
}