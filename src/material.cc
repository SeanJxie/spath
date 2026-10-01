#include "material.hh"

Bsdf_sample Diffuse_material::sample(
    const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
) const {
    return m_bsdf->sample(outgoing_direction, intersection, sample);
}