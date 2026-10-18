#include "mesh.hh"

Aabb Mesh::primitive_get_aabb(unsigned int i) const {
    const Mesh_primitive& p = m_primitives[i];
    const Vec3& v1 = m_vertex_lookup[p.i1];
    const Vec3& v2 = m_vertex_lookup[p.i2];
    const Vec3& v3 = m_vertex_lookup[p.i3];

    Vec3 min = {
        std::min({v1.x, v2.x, v3.x}),
        std::min({v1.y, v2.y, v3.y}),
        std::min({v1.z, v2.z, v3.z})
    };

    Vec3 max = {
        std::max({v1.x, v2.x, v3.x}),
        std::max({v1.y, v2.y, v3.y}),
        std::max({v1.z, v2.z, v3.z})
    };

    return Aabb{min, max};
}

bool Mesh::primitive_intersect(unsigned int i, const Ray& r, double& t) const {
    // https://en.wikipedia.org/wiki/M%C3%B6ller%E2%80%93Trumbore_intersection_algorithm
    const Mesh_primitive& p = m_primitives[i];

    const Vec3& v1 = m_vertex_lookup[p.i1];
    const Vec3& v2 = m_vertex_lookup[p.i2];
    const Vec3& v3 = m_vertex_lookup[p.i3];

    Vec3 e1 = v2 - v1;
    Vec3 e2 = v3 - v1;

    Vec3 h = r.direction.cross(e2);
    double det = e1.dot(h);

    // Reject parallel rays
    if (std::abs(det) < EPSILON) {
        return false;
    }

    double inv_det = 1.0 / det;

    Vec3 s = r.origin - v1;
    double u = inv_det * s.dot(h);

    if (u < 0.0 || u > 1.0) {
        return false;
    }

    Vec3 q = s.cross(e1);
    double v = inv_det * r.direction.dot(q);

    if (v < 0.0 || u + v > 1.0) {
        return false;
    }

    double candidate_t = inv_det * e2.dot(q);

    if (candidate_t <= INTERSECT_MIN_T) {
        return false;
    }

    t = candidate_t;
    return true;
}

void Mesh::load_from_obj(const char* filename) {
    std::ifstream file(filename);
    std::string keyword;

    Vec3 tmp_vec3;
    unsigned int i1, i2, i3;

    while (file >> keyword) {
        if (keyword == "v") {
            file >> tmp_vec3.x >> tmp_vec3.y >> tmp_vec3.z;
            m_vertex_lookup.push_back(tmp_vec3);
        } else if (keyword == "vn") {
            file >> tmp_vec3.x >> tmp_vec3.y >> tmp_vec3.z;
            m_vertex_normals.push_back(tmp_vec3);
        } else if (keyword == "f") {
            file >> i1 >> i2 >> i3;
            m_primitives.push_back(Mesh_primitive{i1 - 1, i2 - 1, i3 - 1});

            // Precompute normal for this triangle (primitive)
            // assuming CCW winding
            const Vec3& v1 = m_vertex_lookup[i1 - 1];
            const Vec3& v2 = m_vertex_lookup[i2 - 1];
            const Vec3& v3 = m_vertex_lookup[i3 - 1];

            Vec3 normal = (v2 - v1).cross(v3 - v1).normalized();
            m_primitive_normals.push_back(normal);

            ++m_num_primitives;
        }
    }
}

Aabb Mesh::get_bounding_box_local() const {
    if (m_primitives.size() == 0) {
        return {};
    }
    
    Aabb out = primitive_get_aabb(0);
    for (int i = 1; i < m_num_primitives; ++i) {
        out = out + primitive_get_aabb(i);
    }

    return out;
}

bool Mesh::intersect_t_local(const Ray& r, double& t) const {
    int dummy;
    double closest_t = INTERSECT_MAX_T;

    if (!m_bvh.intersect(r, 0, dummy, closest_t, m_primitive_intersect_callback)) {
        return false;
    }

    t = closest_t; // return the distance we found
    return true;
}

bool Mesh::intersect_local(const Ray& r, Shape_intersection& intersection) const {
    int i;
    double closest_t = INTERSECT_MAX_T;
    if (m_bvh.intersect(r, 0, i, closest_t, m_primitive_intersect_callback)) {
        Mesh_primitive p = m_primitives[i];

        intersection.t = closest_t;
        intersection.point = r.at(closest_t);

        // If we're not using smooth shading,
        // where we interpolate over vertex normals instead
        intersection.normal = m_primitive_normals[i];

        return true;
    }

    return false;
}

Shape_sample Mesh::sample_surface_local(const Vec2& sample) const {
    return Shape_sample{}; // Only used for emissives
}