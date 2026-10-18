#include "aabb.hh"

bool Aabb::intersect(const Ray& ray, double max_t) const {
    // Slab method for AABBs
    Vec3 o = ray.origin;
    Vec3 d = ray.direction;

    double t_lo_x = (min.x - o.x) / d.x;
    double t_hi_x = (max.x - o.x) / d.x;

    double t_lo_y = (min.y - o.y) / d.y;
    double t_hi_y = (max.y - o.y) / d.y;

    double t_lo_z = (min.z - o.z) / d.z;
    double t_hi_z = (max.z - o.z) / d.z;
    
    double t_clo_x = std::min(t_lo_x, t_hi_x);
    double t_clo_y = std::min(t_lo_y, t_hi_y);
    double t_clo_z = std::min(t_lo_z, t_hi_z);

    double t_far_x = std::max(t_lo_x, t_hi_x);
    double t_far_y = std::max(t_lo_y, t_hi_y);
    double t_far_z = std::max(t_lo_z, t_hi_z);

    double t_clo = std::max(std::max(t_clo_x, t_clo_y), t_clo_z);
    double t_far = std::min(std::min(t_far_x, t_far_y), t_far_z);

    // Second condition for bounds checking
    return t_clo <= t_far && (t_far >= INTERSECT_MIN_T && t_clo <= max_t);
}

Vec3 Aabb::get_centroid() const {
    return (min + max) * 0.5;
}