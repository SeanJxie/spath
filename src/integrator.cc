#include "integrator.hh"

Vec3 Path_integrator::incoming_radiance(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const {

    if (depth >= m_max_bounces) {
        return Vec3{0.0, 0.0, 0.0};
    }

    ShapeIntersection intersection;
    bool we_have_a_hit = scene.intersect(ray, intersection); // it is 3am, but I need to get this done

    if (!we_have_a_hit) {
        // RTIOW style skybox, 
        // where we return a sky colour based on y coordiante of the ray direction
        // to generate a white to blue gradient

        double blue_weight = 0.5 * (ray.direction.y + 1.0);
        return Vec3{0.5, 0.7, 1.0} * blue_weight + Vec3{1.0, 1.0, 1.0} * (1.0 - blue_weight);
    }

    // Hit object
    // FOR TESTING, TMP. Should place this within material, within shape, and within ShapeIntersection
    //Lambertian_bsdf tmp(Vec3{0.8, 0.5, 0.4}); 

    // WE SHALL ASSUME bsdf.sample() takes GLOBAL and outputs GLOBAL, all the local stuff happens inside the bsdf
    // We multiply ray.direction * -1.0 since bsdf.sample would expect an outgoing radiance direction, 
    // not incoming ray direction
    //Bsdf_sample sample = tmp.sample(ray.direction * -1.0, intersection, sampler.get_2d());

    Bsdf_sample sample = intersection.sample(ray.direction * -1.0, sampler.get_2d());

    // Spawn the ray slightly above the surface to avoid intersecting with the surface again
    Ray next_ray{intersection.position + intersection.normal * EPSILON, sample.incoming_direction};

    // Evaluate the rendering equation!
    Vec3 next_incoming_radiance = incoming_radiance(next_ray, scene, sampler, depth + 1);

    double cosine_theta = std::max(0.0, intersection.normal.dot(sample.incoming_direction));

    return sample.bsdf_value * next_incoming_radiance * (cosine_theta / sample.incoming_direction_pdf);
}


