#ifndef MESH_HH
#define MESH_HH

#include "shape.hh"

struct Mesh_triangle {
    unsigned int i1, i2, i3; // CCW winding order
};

struct Mesh : public Shape {
    void add_triangle();

    std::vector<std::unique_ptr<Vec3>> m_vertex_lookup;
};

#endif /* MESH_HH */