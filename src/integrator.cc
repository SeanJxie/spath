#include "integrator.hh"

Vec3 Path_integrator::incoming_radiance(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const {

    if (depth >= m_max_bounces) {
        return Vec3{0.0, 0.0, 0.0};
    }

    ShapeIntersection intersection;

    if (!scene.intersect(ray, intersection)) {
        // RTIOW style skybox, where we return a sky colour based on y coordiante of the 
        // ray direction to generate a white to blue gradient
        // double blue_weight = 0.5 * (ray.direction.y + 1.0);
        // return Vec3{0.5, 0.7, 1.0} * blue_weight + Vec3{1.0, 1.0, 1.0} * (1.0 - blue_weight);
        return Vec3{0.0, 0.0, 0.0};
    }

    // Ray has hit, and intersection is populated

    Vec3 direct_radiance = VEC3_ZERO;
    Vec3 indirect_radiance = VEC3_ZERO;
    bool hit_light = false;

    if (m_use_next_event_estimation) {

        // Choose light
        const Shape* light = scene.sample_light(sampler.get_1d());
        Vec3 light_point = light->sample_surface(sampler.get_2d());
        

        Ray shadow_ray = intersection.cast_ray_towards(light_point);
        ShapeIntersection shadow_ray_intersection;
        if (scene.intersect(shadow_ray, shadow_ray_intersection)) {
            // Check for obstruction
            if (shadow_ray_intersection.position.equal_approximate(light_point)) {
                hit_light = true;
                double light_pdf = 1.0 / (static_cast<double>(scene.m_num_lights) * light->surface_area());
                Vec3 emitted_radiance = light->m_material->emmited_radiance(shadow_ray.direction * -1.0);
                Vec3 bsdf_value = intersection.bsdf_value(ray.direction * -1.0, shadow_ray.direction);
                double cos_surface =
                    std::max(0.0, intersection.normal.dot(shadow_ray.direction));

                double cos_light =
                    std::max(0.0, shadow_ray_intersection.normal.dot(shadow_ray.direction * -1.0));

                double distance_squared = (light_point - intersection.position).length_squared();

                direct_radiance = emitted_radiance * bsdf_value * cos_surface * cos_light * (1.0 / (light_pdf * distance_squared));
            }
        }
    }

    // We multiply ray.direction * -1.0 since bsdf.sample would expect an outgoing radiance direction
    Bsdf_sample sample = intersection.sample(ray.direction * -1.0, sampler.get_2d());

    // Spawn the ray slightly above the surface to avoid intersecting with the surface again
    Ray next_ray{intersection.position + intersection.normal * EPSILON, sample.incoming_direction};

    // Evaluate the rendering equation!

    // L_i
    Vec3 next_incoming_radiance = incoming_radiance(next_ray, scene, sampler, depth + 1);

    // |n * w_i|
    double cosine_theta = std::max(0.0, intersection.normal.dot(sample.incoming_direction));


    // The integral           f_r(x, w_i, w_o)    L_i(x, w_i)              |n * w_i| / p(w_i)
    indirect_radiance = sample.bsdf_value * next_incoming_radiance * (cosine_theta / sample.incoming_direction_pdf);

    // The L_e term before the integral
    Vec3 emitted_radiance = VEC3_ZERO;
    if (!m_use_next_event_estimation || depth == 0) {
        emitted_radiance = intersection.material->emmited_radiance(ray.direction * -1.0);
    }

    return emitted_radiance + indirect_radiance + direct_radiance;
}


