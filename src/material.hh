#ifndef MATERIAL_HH
#define MATERIAL_HH

#include "bsdf.hh"

struct Material {
    virtual ~Material() = default;
    Bsdf_sample sample(
        const Vec3& outgoing_direction, const Surface_intersection& intersection, const Vec2& sample
    ) const {
        return m_bsdf->sample(outgoing_direction, intersection, sample);
    }

    Vec3 bsdf_value(
        const Vec3& outgoing_direction, const Vec3& incoming_direction, const Surface_intersection& intersection
    ) const {
        return m_bsdf->value(outgoing_direction, incoming_direction, intersection);
    }

    virtual Vec3 emmited_radiance(const Vec3& outgoing_direction) const {
        return m_emitted_radiance;
    }

    std::unique_ptr<Bsdf> m_bsdf;

    // Tmp for now
    Vec3 m_emitted_radiance;
};

struct Diffuse_material : public Material {
    Diffuse_material(const Vec3& albedo, const Vec3& emission) {
        m_bsdf = std::make_unique<Lambertian_bsdf>(albedo);
        m_emitted_radiance = emission;
    };
};

#endif /* MATERIAL_HH */