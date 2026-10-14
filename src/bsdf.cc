#include "bsdf.hh"
#include "shape.hh"

Bsdf_sample Lambertian_bsdf::sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
    Bsdf_sample out;

    out.value = m_albedo * (1.0 / PI);

    // This is local with normal (0, 0, 1). Before we send it out for use in the integrator,
    // we need to transform it to world space
    Vec3 local_wi = map_to_cosine_weighted_unit_hemisphere(sample);

    out.wi = intersection.local_space.to_world(local_wi);

    out.pdf = intersection.normal.dot(out.wi) / PI;

    return out;
}

Vec3 Lambertian_bsdf::value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    return m_albedo * (1.0 / PI);
}

Bsdf_sample Mirror_bsdf::sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
    
}

Vec3 Mirror_bsdf::value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {

}