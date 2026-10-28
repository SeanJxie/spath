#ifndef MESH_HH
#define MESH_HH

#include <sstream>

#include "fast_obj.hh"

#include "shape.hh"
#include "bvh.hh"

// These are triangles for now (and maybe for ever)
struct Mesh_primitive {
    // CCW winding
    unsigned int iv1, iv2, iv3; // vertex coordinates
    unsigned int it1, it2, it3; // vertex texture
    unsigned int in1, in2, in3; // vertex normal
    unsigned long uid; // tmp for now
};

struct Mesh : public Shape {
    Mesh(const char* obj_filename, const Vec3& position, const Vec3& scale, const Vec3& rotation, bool smooth_shading) {
        // The "local space" of a mesh is just the original
        // set of coordinates in the OBJ file
        
        // Apply transforms
        m_local_to_world = translate_transform(position) *
                           scale_transform(scale) * 
                           rotate_transform(rotation);

        m_world_to_local = m_local_to_world.inverse();

        // Add all the triangles to this mesh
        // surface area is accumulated inside
        load_from_obj(obj_filename);

        aabb_function aabb_callback = [this](unsigned int i) {
            return primitive_get_aabb(i);
        };

        m_bvh.build(m_num_primitives, aabb_callback);

        m_use_smooth_shading = smooth_shading;
        
        m_type = SHAPE_MESH;
    };

    intersect_function m_primitive_intersect_callback = [this](unsigned int i, const Ray& r, Primitive_intersection& p) {
        return primitive_intersect(i, r, p);
    };

    Aabb get_bounding_box_local() const;
    bool intersect_t_local(const Ray& r, double& t) const;
    bool intersect_local(const Ray& r, Shape_intersection& intersection) const;
    Surface_sample sample_surface_local(const Vec2& sample) const;
    Solid_angle_sample sample_solid_angle_world(const Vec3& x, const Vec2& sample) const;
    double pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const;

    void load_from_obj(const char* filename);

    // Functions that operate on Mesh_primitives
    // These COULD be defined as method of Mesh_primitive,
    // but I want Mesh_primitive to remain strictly data
    Aabb primitive_get_aabb(unsigned int i) const;
    bool primitive_intersect(unsigned int i, const Ray& r, Primitive_intersection&) const;

    Bvh m_bvh; // owns its own BVH, operating over m_primitives
    std::vector<Mesh_primitive> m_primitives;
    std::vector<Vec3> m_primitive_normals;
    std::vector<Vec3> m_vertex_normals;
    std::vector<Vec3> m_vertex_lookup;
    int m_num_primitives = 0;

    bool m_use_smooth_shading;
};

std::vector<unsigned int> parse_vertex_data(std::string v);

#endif /* MESH_HH */