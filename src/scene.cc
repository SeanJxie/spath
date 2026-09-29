#include "scene.hh"

void Scene::add_shape(std::unique_ptr<Shape> shape) {
    m_shapes.push_back(std::move(shape));
}

void Scene::build() {
    m_bvh.build(m_shapes);
}

bool Scene::intersect(const Ray& ray, ShapeIntersection& intersection) const {
    
    if (m_use_acceleration_structure) {
        return m_bvh.intersect(ray, intersection, 0);
    } 

    int i;
    int n_shapes = m_shapes.size();
    ShapeIntersection tmp;
    bool hit = false;
    
    for (i = 0; i < n_shapes; ++i) {
        // By the end, intersection should store the closest hit t
        if (m_shapes[i]->intersect(ray, tmp) && tmp.t < intersection.t) {
            intersection = tmp;
            hit = true;
        }
    }

    

    return hit;
}