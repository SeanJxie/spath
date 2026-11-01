#include "mesh.hh"

Aabb Mesh::primitive_get_aabb(unsigned int i) const {
    const Mesh_primitive& p = m_primitives[i];
    const Vec3& v1 = m_vertex_lookup[p.iv1];
    const Vec3& v2 = m_vertex_lookup[p.iv2];
    const Vec3& v3 = m_vertex_lookup[p.iv3];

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

bool Mesh::primitive_intersect(unsigned int i, const Ray& r, Primitive_intersection& p) const {
    // https://en.wikipedia.org/wiki/M%C3%B6ller%E2%80%93Trumbore_intersection_algorithm
    const Mesh_primitive& prim = m_primitives[i];

    const Vec3& v1 = m_vertex_lookup[prim.iv1];
    const Vec3& v2 = m_vertex_lookup[prim.iv2];
    const Vec3& v3 = m_vertex_lookup[prim.iv3];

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

    p.t = candidate_t;
    p.u = u;
    p.v = v;
    
    return true;
}

std::vector<unsigned int> parse_vertex_data(std::string v) {
    std::vector<unsigned int> data;
    std::stringstream s(v);
    std::string token;

    while (std::getline(s, token, '/')) {
        if (!token.empty()) {
            data.push_back(std::stoi(token));
        } else {
            data.push_back(0);
        }
    }

    return data;
}

void Mesh::load_from_obj(const char* filename) {

    std::cout << "Loading OBJ with fast_obj" << std::endl;
    
    fastObjMesh* mesh = fast_obj_read(filename);

    // Copy positions
    m_vertex_lookup.resize(mesh->position_count);

    for (unsigned int i = 0; i < mesh->position_count; ++i) {
        m_vertex_lookup[i] = Vec3{
            mesh->positions[3 * i + 0],
            mesh->positions[3 * i + 1],
            mesh->positions[3 * i + 2]
        };
    }

    // Copy vertex normals
    m_vertex_normals.resize(mesh->normal_count);

    for (unsigned int i = 0; i < mesh->normal_count; ++i) {
        m_vertex_normals[i] = Vec3{
            mesh->normals[3 * i + 0],
            mesh->normals[3 * i + 1],
            mesh->normals[3 * i + 2]
        };
    }

    // Build triangle primitives
    m_primitives.resize(mesh->face_count);
    m_primitive_normals.resize(mesh->face_count);
    m_num_primitives = mesh->face_count;

    unsigned int offset = 0;

    for (unsigned int i = 0; i < mesh->face_count; ++i) {
        unsigned int count = mesh->face_vertices[i]; // Assuming triangular faces

        fastObjIndex a = mesh->indices[offset + 0];
        fastObjIndex b = mesh->indices[offset + 1];
        fastObjIndex c = mesh->indices[offset + 2];

        m_primitives[i] = Mesh_primitive{
            a.p, b.p, c.p,
            a.t, b.t, c.t,
            a.n, b.n, c.n,
            global_primitive_count++
        };

        // Compute primitive normal
        const Vec3& v0 = m_vertex_lookup[a.p];
        const Vec3& v1 = m_vertex_lookup[b.p];
        const Vec3& v2 = m_vertex_lookup[c.p];

        m_primitive_normals[i] = (v1 - v0).cross(v2 - v0).normalized();

        offset += count;
    }

    fast_obj_destroy(mesh);

    std::cout << "Finished loading OBJ with fast_obj" << std::endl;

    // std::ifstream file(filename);
    // std::string keyword;

    // Vec3 tmp_vec3;
    // std::string v_str1, v_str2, v_str3;
    // std::vector<unsigned int> v_data1, v_data2, v_data3;

    // Uniform_sampler uid_sampler(123);

    // while (file >> keyword) {
    //     if (keyword == "v") {
    //         file >> tmp_vec3.x >> tmp_vec3.y >> tmp_vec3.z;
    //         m_vertex_lookup.push_back(tmp_vec3);
    //     } else if (keyword == "vn") {
    //         file >> tmp_vec3.x >> tmp_vec3.y >> tmp_vec3.z;
    //         m_vertex_normals.push_back(tmp_vec3);
    //     } else if (keyword == "f") {
    //         file >> v_str1 >> v_str2 >> v_str3;

    //         // Order is [ vertex, vertex texture, vertex normal ]
    //         v_data1 = parse_vertex_data(v_str1);
    //         v_data2 = parse_vertex_data(v_str2);
    //         v_data3 = parse_vertex_data(v_str3);

    //         m_primitives.push_back(
    //             Mesh_primitive{
    //                 v_data1[0] - 1, 
    //                 v_data2[0] - 1, 
    //                 v_data3[0] - 1,

    //                 v_data1[1] - 1, 
    //                 v_data2[1] - 1, 
    //                 v_data3[1] - 1,

    //                 v_data1[2] - 1, 
    //                 v_data2[2] - 1, 
    //                 v_data3[2] - 1,

    //                 global_primitive_count++
    //             }
    //         );

    //         // Precompute normal for this triangle (primitive)
    //         // assuming CCW winding
    //         const Vec3& v1 = m_vertex_lookup[v_data1[0] - 1];
    //         const Vec3& v2 = m_vertex_lookup[v_data2[0] - 1];
    //         const Vec3& v3 = m_vertex_lookup[v_data3[0] - 1];

    //         Vec3 normal = (v2 - v1).cross(v3 - v1).normalized();
    //         m_primitive_normals.push_back(normal);

    //         ++m_num_primitives;
    //     }
    // }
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
    Primitive_intersection closest_isect;
    closest_isect.t = INTERSECT_MAX_T;

    if (!m_bvh.intersect(r, 0, dummy, closest_isect, m_primitive_intersect_callback)) {
        return false;
    }

    t = closest_isect.t; // return the distance we found
    return true;
}

bool Mesh::intersect_local(const Ray& r, Shape_intersection& intersection) const {
    int i;
    Primitive_intersection closest_isect;
    closest_isect.t = INTERSECT_MAX_T;

    if (m_bvh.intersect(r, 0, i, closest_isect, m_primitive_intersect_callback)) {
        Mesh_primitive p = m_primitives[i];

        intersection.t = closest_isect.t;
        intersection.point = r.at(closest_isect.t);
        intersection.set_shape(this);
        intersection.set_primitive_uid(p.uid);

        if (m_use_smooth_shading) {
            // Interpolate the vertex normals using the stored intersection barycentric coords

            double u = closest_isect.u;
            double v = closest_isect.v;

            Vec3 n1 = m_vertex_normals[p.in1];
            Vec3 n2 = m_vertex_normals[p.in2];
            Vec3 n3 = m_vertex_normals[p.in3];

            // Weigh the normals according to u, v, w = (1-u-v), with u+v+w=1
            intersection.normal = (n1 * (1.0 - u - v) + n2 * u + n3 * v).normalized();

        } else {
            // Just use the precomputed normal according to triangle face
            intersection.normal = m_primitive_normals[i];
        }

        return true;
    }

    return false;
}

Surface_sample Mesh::sample_surface_local(const Vec2& sample) const {
    std::cout << "Mesh::sample_surface_local is not implemented" << std::endl;
    return Surface_sample{}; // no need for emissive meshes for now
}

Solid_angle_sample Mesh::sample_solid_angle_world(const Vec3& x, const Vec2& sample) const {
    std::cout << "Mesh::sample_solid_angle_world is not implemented" << std::endl;
    return Solid_angle_sample{};
}

double Mesh::pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const {
    std::cout << "Mesh::pdf_solid_angle_world is not implemented" << std::endl;
    return 0.0;
}