#ifndef MATERIAL_HH
#define MATERIAL_HH

#include "bsdf.hh"

struct Material {
    virtual Bsdf_sample sample(
        const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
    ) const = 0;

    virtual ~Material() = default;
};

struct Diffuse_material : public Material {
    Diffuse_material(const Vec3& albedo) {
        m_bsdf = std::make_unique<Lambertian_bsdf>(albedo);
    };

    Bsdf_sample sample(const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample) const;

    std::unique_ptr<Bsdf> m_bsdf;
};

#endif /* MATERIAL_HH */