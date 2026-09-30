#include "integrator.hh"

Vec3 Path_integrator::incoming_radiance(const Ray& ray, const Scene& scene, const Sampler& sampler) const {

    ShapeIntersection intersection;
    bool we_have_a_hit = scene.intersect(ray, intersection); // it is 3am, but I need to get this done

    if (!we_have_a_hit) {
        // RTIOW style skybox, 
        // where we return a sky colour based on y coordiante of the ray direction
        // to generate a white to blue gradient

        double blue_weight = 0.5 * (ray.direction.y + 1.0);
        return Vec3{0.5, 0.7, 1.0} * blue_weight + Vec3{1.0, 1.0, 1.0} * (1.0 - blue_weight);
    }

    return Vec3{0.0, 0.0, 0.0};
}


