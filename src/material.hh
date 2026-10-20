#ifndef MATERIAL_HH
#define MATERIAL_HH

#include "bsdf.hh"

struct Material {
    virtual ~Material() = default;
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
        return m_bsdf->sample(wo, intersection, sample);
    }

    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
        return m_bsdf->value(wo, wi, intersection);
    }

    double pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
        return m_bsdf->pdf(wo, wi, intersection);
    }

    Vec3 emitted() const {
        return m_emitted_radiance;
    }

    std::unique_ptr<Bsdf> m_bsdf;

    // Tmp for now
    Vec3 m_emitted_radiance;
    bool only_delta;
};

struct Diffuse_material : public Material {
    Diffuse_material(const Vec3& albedo, const Vec3& emission) {
        m_bsdf = std::make_unique<Lambertian_bsdf>(albedo);
        m_emitted_radiance = emission;
        only_delta = false;
    };
};

struct Mirror_material : public Material {
    Mirror_material(const Vec3& reflectance, const Vec3& emission) {
        m_bsdf = std::make_unique<Mirror_bsdf>(reflectance);
        m_emitted_radiance = emission;
        only_delta = true;
    };
};

struct Glossy_material : public Material {
    Glossy_material(const Vec3& albedo, const Vec3& reflectance, const Vec3& emission) {
        auto mix = std::make_unique<Mixed_bsdf>();
        // Scale the albedo so that albedo + reflectance doesn't overshoot 1
        mix->add_bsdf(std::make_unique<Lambertian_bsdf>(albedo * (VEC3_ONE - reflectance)));
        mix->add_bsdf(std::make_unique<Mirror_bsdf>(reflectance));
        m_bsdf = std::move(mix);

        m_emitted_radiance = emission;
        only_delta = false;
    };
};

#endif /* MATERIAL_HH */