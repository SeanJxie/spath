#ifndef BVH_HH
#define BVH_HH

#include <memory>
#include <vector>
#include <iostream>
#include <fstream>

#include "shape.hh"

const int BVH_LEAF_SIZE_MAX = 1;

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
    void build(const std::vector<std::unique_ptr<Shape>>& shapes);
    int build_node(int range_start, int range_size, int depth);

    bool intersect(const Ray& ray, Surface_intersection& intersection, int root_index) const;

    void save_to_disk(const char* filename) const;

    std::vector<const Shape*> m_shape_lookup;

    // Root at 0
    std::vector<bvh_node> m_node_lookup;
};

#endif /* BVH_HH */