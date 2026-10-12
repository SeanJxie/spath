#include "integrator.hh"

Vec3 Path_integrator::li_recursive(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const {
    // This is a very intuitive approach, since the rendering equation is recursive itself. That is,
    // to know the current L_i(ray), we need to know the next L_i(next_ray), since it's used in the intgral term
    // of the rendering equation 

    if (depth >= m_max_bounces) {
        return VEC3_ZERO;
    }

    Surface_intersection x;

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

            Surface_intersection shadow_ray_intersection;
            if (scene.intersect(shadow_ray, shadow_ray_intersection)) {
                // Check for obstruction
                if (shadow_ray_intersection.point.equal_approximate(y.point)) {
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
                              / (y.normal.dot(shadow_ray.direction * -1.0));

                    Vec3 le = light->m_material->emmited_radiance(shadow_ray.direction * -1.0);
                    Vec3 bsdf_value = x.bsdf_value(ray.direction * -1.0, shadow_ray.direction);

                    // Angle between surface normal and light direction
                    double cos_theta_x = std::max(0.0, x.normal.dot(shadow_ray.direction));
                    
                    // Now we construct the Monte Carlo estimator for direct lighting
                    direct_radiance = le * bsdf_value * (cos_theta_x / pdf);
                }
            }
        }
    }

    // We multiply ray.direction * -1.0 since bsdf.sample would expect an outgoing radiance direction
    Bsdf_sample sample = x.sample(ray.direction * -1.0, sampler.get_2d());

    // Spawn the ray slightly above the surface to avoid intersecting with the surface again
    Ray next_ray{x.point + x.normal * EPSILON, sample.incoming_direction};

    // Evaluate the rendering equation!

    // L_i
    Vec3 next_incoming_radiance = li_recursive(next_ray, scene, sampler, depth + 1);

    // |n * w_i|
    double cosine_theta = std::max(0.0, x.normal.dot(sample.incoming_direction));

    // The integral     f_r(x, w_i, w_o)    L_i(x, w_i)              |n * w_i| / p(w_i)
    indirect_radiance = sample.bsdf_value * next_incoming_radiance * (cosine_theta / sample.incoming_direction_pdf);

    // The L_e term before the integral
    Vec3 emitted_radiance = VEC3_ZERO;
    if (!m_use_nee || depth == 0) {
        emitted_radiance = x.material->emmited_radiance(ray.direction * -1.0);
    }

    return emitted_radiance + direct_radiance + indirect_radiance;
}

Vec3 Path_integrator::li_iterative(const Ray& ray, const Scene& scene, Sampler& sampler) const {
    // Iterative approach is a little different, since we don't have the ability to 
    // recursively query the L_i of the next ray. Should be a little faster though, and 
    // easier to port to the GPU
    //
    // The conventional solution to this is to keep a maximum value (i.e. white) "throughput" radiance
    // usually called beta, and then have each ray bounce modify that throughput
}