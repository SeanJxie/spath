#ifndef AABB_HH
#define AABB_HH

#include <algorithm>

#include "vector.hh"
#include "ray.hh"

struct Aabb {
    Vec3 min, max;

    Aabb operator+(const Aabb& o) const {
        return Aabb{
            Vec3{std::min(min.x, o.min.x), std::min(min.y, o.min.y), std::min(min.z, o.min.z)}, 
            Vec3{std::max(max.x, o.max.x), std::max(max.y, o.max.y), std::max(max.z, o.max.z)}
        };
    }

    bool intersect(const Ray& ray, double max_t) const;

    Vec3 get_centroid() const;
};

#endif /* AABB_HH */