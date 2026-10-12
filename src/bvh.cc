#include "bvh.hh"
#include <algorithm>

void Bvh::build(const std::vector<std::unique_ptr<Shape>>& shapes) {

    if (shapes.empty()) {
        return;
    }

    // Populate our shape lookup table with "non owning access" to raw Shape pointers
    for (const std::unique_ptr<Shape>& shape : shapes) {
        m_shape_lookup.push_back(shape.get());
    }

    build_node(0, m_shape_lookup.size(), 0);
}

int Bvh::build_node(int range_start, int range_size, int depth) {
    // Top-down construction of binary BVH

    // Construct root bounding box that enclose all objects in our range
    Aabb root_bounding_box = m_shape_lookup[range_start]->get_bounding_box();

    for (int i = range_start + 1; i < range_start + range_size; ++i) {
        root_bounding_box = root_bounding_box + m_shape_lookup[i]->get_bounding_box();
    }

    // Create and add the current node to m_node_lookup
    int node_index = static_cast<int>(m_node_lookup.size()); // index of this node in m_node_lookup
    m_node_lookup.push_back(
        bvh_node{
            range_start, range_size,
            root_bounding_box,
            -1, -1,
            depth
        }
    );

    // No more partitioning if leaf contains BVH_LEAF_SIZE_MAX or less shapes
    if (range_size <= BVH_LEAF_SIZE_MAX) {
        return node_index;
    }

    // Identitfy the dimension that has the longest span.
    // For example, in the 2D box below, the horizontal x-axis
    // has the longest span.
    //  _________
    // |        |
    // |________| 
    // 
    // then sort m_shape_lookup by that dimension
    Vec3 spans = root_bounding_box.max - root_bounding_box.min;

    // Sort along x
    int axis = 0;
    double longest_axis = spans.x;

    // Sort along y
    if (spans.y > longest_axis) {
        longest_axis = spans.y;
        axis = 1;
    } 

    // Sort along z
    if (spans.z > longest_axis) {
        axis = 2;
    }

    auto comparison_function = [axis](const Shape* a, const Shape* b) {
        Vec3 centroid_a = a->get_bounding_box().get_centroid();
        Vec3 centroid_b = b->get_bounding_box().get_centroid();

        if (axis == 0) return centroid_a.x < centroid_b.x;
        if (axis == 1) return centroid_a.y < centroid_b.y;
        return centroid_a.z < centroid_b.z;
    };

    // nth_element partially sorts the shapes so that all shapes left of the middle element will
    // have bounding box centroid less than the middle element (along the chosen axis), 
    // and all shapes right of the middle element will have bounding box centroid greater than 
    // the middle middle element (along the chosen axis)

    int middle = range_size / 2;
    auto start_iterator = m_shape_lookup.begin() + range_start;

    std::nth_element(
        start_iterator, 
        start_iterator + middle,
        start_iterator + range_size, 
        comparison_function
    );

    // Build left and right children
    int left_index = build_node(range_start, middle, depth + 1);
    int right_index = build_node(range_start + middle, range_size - middle, depth + 1);

    m_node_lookup[node_index].left = left_index;
    m_node_lookup[node_index].right = right_index;

    return node_index;
}

// DFS traversal of BVH
bool Bvh::intersect(const Ray& ray, Surface_intersection& intersection, int root_index) const {

    if (m_node_lookup.empty()) {
        return false;
    }

    const bvh_node& current = m_node_lookup[root_index];

    // Missed the whole darn box
    if (!current.bounding_box.intersect(ray)) {
        return false;
    }

    if (current.is_leaf()) {
        // A leaf may not contain only one shape, so we do our 
        // regular "brute force" closest-intersection check on the shapes inside the leaf

        double closest_t = intersection.t;
        Surface_intersection tmp;
        bool hit = false;

        for (int i = current.range_start; i < current.range_start + current.range_size; ++i) {
            // By the end, intersection should store the closest hit t
            if (m_shape_lookup[i]->intersect(ray, tmp) && tmp.t < intersection.t) {
                intersection = tmp;
                hit = true;
            }
        }

        return hit;
    }

    // DFS since we want to get to a potential shape intersection as soon as possible
    bool hit_left = intersect(ray, intersection, current.left);
    bool hit_right = intersect(ray, intersection, current.right);

    return hit_left || hit_right;
}

void Bvh::save_to_disk(const char* filename) const {
    std::ofstream output(filename);
    for (const bvh_node& node : m_node_lookup) {
        // Should probably have << operator override for Aabb
        output << node.bounding_box.min 
               << " " 
               << node.bounding_box.max 
               << " "
               << node.depth
               << std::endl;
    }

    output.close();
}