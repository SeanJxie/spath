#ifndef BASIS_HH
#define BASIS_HH

#include "vector.hh"

struct Orthnormal_basis {

    Orthnormal_basis() {}

    // Construct basis from normal
    Orthnormal_basis(const Vec3& normal) : m_normal(normal) {

        // Choose a vector that isn't parallel to normal
        Vec3 nonparallel;
        if (std::abs(normal.x) < 0.9) {
            nonparallel = Vec3{1.0, 0.0, 0.0};
        } else {
            nonparallel = Vec3{0.0, 1.0, 0.0};
        }

        m_tangent = nonparallel.cross(normal).normalized();
        m_bitangent = normal.cross(m_tangent);
    }

    Vec3 to_world(const Vec3& point) const;
    Vec3 from_world(const Vec3& point) const;

    Vec3 m_normal, m_tangent, m_bitangent;
};


#endif /* BASIS_HH */