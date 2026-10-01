#include "material.hh"

Bsdf_sample Diffuse_material::sample(
    const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
) const {
    return m_bsdf->sample(outgoing_direction, intersection, sample);
}

Vec3 Diffuse_material::emmited_radiance(const Vec3& outgoing_direction) const {
    // Emits uniformly, independent of direction
    return m_emitted_radiance;
}