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
    bool intersect(const Ray& ray, ShapeIntersection& intersection) const;

    bool m_use_acceleration_structure = true;
    std::vector<std::unique_ptr<Shape>> m_shapes;
    Bvh m_bvh;
};


#endif /* SCENE_HH */