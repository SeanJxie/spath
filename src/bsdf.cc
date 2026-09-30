#include "bsdf.hh"

Bsdf_sample Lambertian_bsdf::sample(const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
) const {
    Bsdf_sample out;

    out.bsdf_value = m_albedo * (1.0 / PI);

    // This is local with normal (0, 0, 1). Before we send it out for use in the integrator,
    // we need to transform it to world space
    Vec3 local_outgoing_direction = map_to_cosine_weighted_hemisphere(sample);
    Orthnormal_basis local_space(intersection.normal);
    out.incoming_direction = local_space.to_world(local_outgoing_direction);

    out.incoming_direction_pdf = intersection.normal.dot(out.incoming_direction);

    return out;
}