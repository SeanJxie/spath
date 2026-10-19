#ifndef BVH_HH
#define BVH_HH

#include <memory>
#include <vector>
#include <iostream>
#include <fstream>
#include <functional>
#include <algorithm>

#include "shape.hh"

const int BVH_LEAF_SIZE_MAX = 1;

// For construction: given primitive at index i, return bounding box
using aabb_function = std::function<Aabb(unsigned int i)>;

// For traversal: given primitive at index i, ray r, output true/false 
// for intersection and write t to output
struct Primitive_intersection {
    double t, u, v;
};
using intersect_function = std::function<bool(unsigned int i, const Ray& r, Primitive_intersection& p)>;


// Work with indeces pointing at elements in m_shape_lookup of Bvh
struct bvh_node {
    // Represents range of indeces [range_start, range_start + range_size) in m_shape_lookup
    int range_start = -1;
    int range_size = -1;

    // Bounds all shapes specified by the range
    Aabb bounding_box;

    // Children
    int left = -1;
    int right = -1;

    // TMP: used for visualization
    int depth = 0;

    bool is_leaf() const {
        return left == -1;
    }
};

// Binary BVH 
struct Bvh {
public:
    void build(unsigned int num_primitives, const aabb_function& primitive_aabb);

    // t should default to INTERSECT_MAX_T
    bool intersect(const Ray& ray, int root_index, int& primitive_index, Primitive_intersection& p_isect, 
                   const intersect_function& primitive_intersect) const;

    void save_to_disk(const char* filename) const;

private:
    int build_node(int range_start, int range_size, int depth, const aabb_function& primitive_aabb);

    // Store indices to an array the caller owns
    // So we don't need to know what's actually at those
    // indices, so long as the caller passes in the correct
    // aabb_function and intersection_function (which both take
    // these indices as input)
    std::vector<unsigned int> m_primitive_lookup;

    // Root at 0
    std::vector<bvh_node> m_node_lookup;
};

#endif /* BVH_HH */