#ifndef SCENE_HH
#define SCENE_HH

#include <memory>
#include <vector>

#include "shape.hh"
#include "bvh.hh"

struct Scene {
    void add_shape(std::unique_ptr<Shape> shape);
    void build();

    // Return non owning readonly points to shapes that live in m_shapes
    bool intersect(const Ray& ray, Shape_intersection& intersection) const;

    // Just an intersection test, but without needing to populate a Shape_intersection
    // and we can also specify a max for parameter t (useful for occlusion checking)
    bool occluded(const Ray& ray, double max_t) const;

    const Shape* random_light(double sample) const;

    // This is constant unlike our intersection_function (see Scene::intersect)
    aabb_function m_aabb_callback = [this](unsigned int i) {
        return m_shapes[i]->get_bounding_box();
    };

    bool m_use_acceleration_structure = true;
    std::vector<std::unique_ptr<Shape>> m_shapes;
    std::vector<int> m_light_indeces;
    int m_num_lights = 0;
    Bvh m_bvh;
};

#endif /* SCENE_HH */