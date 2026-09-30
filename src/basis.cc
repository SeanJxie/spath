#include "basis.hh"

Vec3 Orthnormal_basis::to_world(const Vec3& point) const {
    return m_tangent * point.x + m_bitangent * point.y + m_normal * point.z;
}