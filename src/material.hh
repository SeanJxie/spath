#ifndef MATERIAL_HH
#define MATERIAL_HH

#include "bsdf.hh"

struct Material {
    virtual Bsdf_sample sample(
        const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
    ) const = 0;

    virtual Vec3 emmited_radiance(const Vec3& outgoing_direction) const = 0;

    virtual ~Material() = default;
};

struct Diffuse_material : public Material {
    Diffuse_material(const Vec3& albedo, const Vec3& emission) : m_emitted_radiance(emission) {
        m_bsdf = std::make_unique<Lambertian_bsdf>(albedo);
    };

    Bsdf_sample sample(const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample) const;
    Vec3 emmited_radiance(const Vec3& outgoing_direction) const;

    std::unique_ptr<Bsdf> m_bsdf;

    // Tmp for now
    Vec3 m_emitted_radiance;
};

#endif /* MATERIAL_HH */