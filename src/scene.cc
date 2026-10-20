#include "scene.hh"

void Scene::add_shape(std::unique_ptr<Shape> shape) {
    m_shapes.push_back(std::move(shape));

    int shape_index = m_shapes.size() - 1;
    
    // Update light mask
    if (!m_shapes.back()->get_material()->emitted().approx(VEC3_ZERO)) {
        m_light_indeces.push_back(shape_index);
    }

    m_num_lights = m_light_indeces.size();
}

void Scene::build() {
    // This is constant unlike our intersection_function (see Scene::intersect)
    aabb_function aabb_callback = [this](unsigned int i) {
        return m_shapes[i]->get_bounding_box();
    };

    m_bvh.build(m_shapes.size(), aabb_callback);
}

bool Scene::intersect(const Ray& ray, Shape_intersection& intersection) const {
    Primitive_intersection closest_isect;
    closest_isect.t = INTERSECT_MAX_T;

    if (m_use_acceleration_structure) {
        // btw, [&] tells the compiler to automatically capture every external 
        // variable used inside the lambda body by reference
        intersect_function m_intersect_callback = [&](unsigned int i, const Ray& r, Primitive_intersection& p) {
            
            // Call the shapes intersection, while also populating the captured
            // intersection
            // It's kind of awkward, since we're "dragging" the Scene::intersect level
            // intersection parameter into the m_bvh.intersect call, but it works
            Shape_intersection candidate;
            if (!m_shapes[i]->intersect(r, candidate)) {
                return false;
            }

            p.t = candidate.t;

            if (p.t > INTERSECT_MIN_T && p.t < closest_isect.t) {
                intersection = candidate;
            }

            return true;
        };

        // We don't need that primitive index i output, since the 
        // intersection has already been populated in the lambda
        int dummy;
        return m_bvh.intersect(ray, 0, dummy, closest_isect, m_intersect_callback);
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

    if (m_use_acceleration_structure) {
        intersect_function m_intersect_callback = [&](unsigned int i, const Ray& r, Primitive_intersection& p) {
            return m_shapes[i]->intersect_t(r, p.t);
        };
        
        Primitive_intersection isect;
        isect.t = max_t;
        int dummy;
        return m_bvh.intersect(ray, 0, dummy, isect, m_intersect_callback);
    }

    Shape_intersection intersection;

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