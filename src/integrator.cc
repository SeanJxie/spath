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

    // We multiply ray.direction * -1.0 since bsdf.sample would expect an outgoing radiance direction, 
    Bsdf_sample sample = intersection.sample(ray.direction * -1.0, sampler.get_2d());


    // Spawn the ray slightly above the surface to avoid intersecting with the surface again
    Ray next_ray{intersection.position + intersection.normal * EPSILON, sample.incoming_direction};

    // Evaluate the rendering equation!

    // L_i
    Vec3 next_incoming_radiance = incoming_radiance(next_ray, scene, sampler, depth + 1);

    // |n * w_i|
    double cosine_theta = std::max(0.0, intersection.normal.dot(sample.incoming_direction));

    // The L_e term before the integral
    Vec3 emitted_radiance = intersection.material->emmited_radiance(ray.direction * -1.0);

    // The integral           f_r(x, w_i, w_o)    L_i(x, w_i)              |n * w_i| / p(w_i)
    Vec3 scattered_radiance = sample.bsdf_value * next_incoming_radiance * (cosine_theta / sample.incoming_direction_pdf);

    return emitted_radiance + scattered_radiance;
}


