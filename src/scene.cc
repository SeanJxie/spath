#include "scene.hh"

void Scene::add_shape(std::unique_ptr<Shape> shape) {
    m_shapes.push_back(std::move(shape));

    int shape_index =  m_shapes.size() - 1;
    
    // Update light mask
    if (m_shapes.back()->m_material->emitted_radiance(VEC3_ZERO) != VEC3_ZERO) {
        m_light_indeces.push_back(shape_index);
    }

    m_num_lights = m_light_indeces.size();
}

void Scene::build() {
    m_bvh.build(m_shapes);
}

bool Scene::intersect(const Ray& ray, Shape_intersection& intersection) const {
    
    if (m_use_acceleration_structure) {
        return m_bvh.intersect(ray, intersection, 0);
    } 

    int n_shapes = m_shapes.size();
    Shape_intersection tmp;
    bool hit = false;
    
    for (int i = 0; i < n_shapes; ++i) {
        // By the end, intersection should store the closest hit t
        if (m_shapes[i]->intersect(ray, tmp) && tmp.t < intersection.t) {
            intersection = tmp;
            hit = true;
        }
    }

    return hit;
}

bool Scene::occluded(const Ray& ray, double max_t) const {
    
    Shape_intersection intersection;

    if (m_use_acceleration_structure) {
        bool hit = m_bvh.intersect(ray, intersection, 0);
        if (hit && intersection.t < max_t) {
            return true;
        }
        return false;
    } 

    int n_shapes = m_shapes.size();
    Shape_intersection tmp;
    bool hit = false;
    
    for (int i = 0; i < n_shapes; ++i) {
        // By the end, intersection should store the closest hit t
        if (m_shapes[i]->intersect(ray, tmp) && tmp.t < intersection.t && tmp.t < max_t) {
            intersection = tmp;
            hit = true;
        }
    }

    return hit;
}

const Shape* Scene::random_light(double sample) const {
    int sampled_light_index = static_cast<int>(sample * m_num_lights);
    return m_shapes[m_light_indeces[sampled_light_index]].get();
}