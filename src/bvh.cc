#include "bvh.hh"

void Bvh::build(unsigned int num_primitives, const aabb_function& primitive_aabb) {

    if (num_primitives == 0) {
        return;
    }

    for (int i = 0; i < num_primitives; ++i) {
        m_primitive_lookup.push_back(i);
    }

    build_node(0, m_primitive_lookup.size(), 0, primitive_aabb);
}

int Bvh::build_node(int range_start, int range_size, int depth, const aabb_function& primitive_aabb) {
    // Top-down construction of binary BVH

    // Construct root bounding box that enclose all objects in our range
    Aabb root_bounding_box = primitive_aabb(m_primitive_lookup[range_start]);

    for (int i = range_start + 1; i < range_start + range_size; ++i) {
        root_bounding_box = root_bounding_box + primitive_aabb(m_primitive_lookup[i]);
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

    // a, b are indices to the actual primitive indices, not indices of
    // m_node_lookup
    auto comparison_function = [axis, primitive_aabb](unsigned int a, unsigned int b) {
        Vec3 centroid_a = primitive_aabb(a).get_centroid();
        Vec3 centroid_b = primitive_aabb(b).get_centroid();

        if (axis == 0) return centroid_a.x < centroid_b.x;
        if (axis == 1) return centroid_a.y < centroid_b.y;
        return centroid_a.z < centroid_b.z;
    };

    // nth_element partially sorts the shapes so that all shapes left of the middle element will
    // have bounding box centroid less than the middle element (along the chosen axis), 
    // and all shapes right of the middle element will have bounding box centroid greater than 
    // the middle middle element (along the chosen axis)

    int middle = range_size / 2;
    auto start_iterator = m_primitive_lookup.begin() + range_start;

    std::nth_element(
        start_iterator, 
        start_iterator + middle,
        start_iterator + range_size, 
        comparison_function
    );

    // Build left and right children
    int left_index = build_node(range_start, middle, depth + 1, primitive_aabb);
    int right_index = build_node(range_start + middle, range_size - middle, depth + 1, primitive_aabb);

    m_node_lookup[node_index].left = left_index;
    m_node_lookup[node_index].right = right_index;

    return node_index;
}

// DFS traversal of BVH
bool Bvh::intersect(const Ray& ray, int root_index, int& primitive_index, Primitive_intersection& p_isect, 
                    const intersect_function& primitive_intersect) const 
    {

    if (m_node_lookup.empty()) {
        return false;
    }

    const bvh_node& current = m_node_lookup[root_index];

    // Missed the whole darn box (within bounds)
    if (!current.bounding_box.intersect(ray, p_isect.t)) {
        return false;
    }

    if (current.is_leaf()) {
        // A leaf may not contain only one shape, so we do our 
        // regular "brute force" closest-intersection check on the shapes inside the leaf

        Primitive_intersection tmp_isect;
        bool hit = false;
        int i_primitive;

        for (int i = current.range_start; i < current.range_start + current.range_size; ++i) {
            i_primitive = m_primitive_lookup[i];

            // By the end, intersection should store the closest hit t
            if (primitive_intersect(i_primitive, ray, tmp_isect) && tmp_isect.t > INTERSECT_MIN_T && tmp_isect.t < p_isect.t) {
                p_isect = tmp_isect;
                primitive_index = i_primitive;
                hit = true;
            }
        }

        return hit;
    }

    // DFS since we want to get to a potential shape intersection as soon as possible
    // a potential quick optimization is to enter the closer child first
    bool hit_left = intersect(ray, current.left, primitive_index, p_isect, primitive_intersect);
    bool hit_right = intersect(ray, current.right, primitive_index, p_isect, primitive_intersect);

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