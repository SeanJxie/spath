#ifndef BSDF_HH
#define BSDF_HH

#include <cmath>
#include <memory>

#include "const.hh"
#include "vector.hh"
#include "sample.hh"
#include "basis.hh"

struct Shape_intersection; // forward declaration to avoid circular includes

struct Bsdf_sample {
    // Radiance is INCOMING, but since rays come FROM the camera, this is really the new direction after ray intersection
    Vec3 wi;
    Vec3 value;
    double pdf;
    bool uses_delta_distribution;
};

struct Bsdf {
    // Inputs and outputs should be in world space all the space conversion should be handled by the methods

    // For when we have an outgoing direction, and we want the BSDF to sample an incoming direction
    // and give a value for that chosen direction
    // 
    // All we need is the child class' value() and pdf() methods. We can handle the 
    // space conversions in this base class
    virtual Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const = 0; 

    // For when we already know the incoming direction, we just want to know the value of the BSDF
    // given the in and out directions
    virtual Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const = 0; 

    // For when we already know the incoming direction, we just want to know the PDF of chosing it
    virtual double pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const = 0;

    // So the child classes can be destroyed
    virtual ~Bsdf() = default;
};

// In the PBRT style, this is the BSDF, and what we have as Bsdf would be the BxDF "lobes"
// I just think this naming is a little more intuitive
struct Mixed_bsdf : public Bsdf {
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const; 
    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const;
    double pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const;

    void add_bsdf(std::unique_ptr<Bsdf> bsdf);

    std::vector<std::unique_ptr<Bsdf>> m_bsdfs;
    int m_num = 0;
    double m_inv_num;
};

struct Lambertian_bsdf : public Bsdf {
    Lambertian_bsdf(const Vec3& albedo) : m_albedo(albedo) {};
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const;
    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const; 
    double pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const;

    Vec3 m_albedo; 
};

struct Mirror_bsdf : public Bsdf {
    Mirror_bsdf(const Vec3& reflectance) : m_reflectance(reflectance) {};
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const;
    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const;
    double pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const;

    Vec3 m_reflectance;
};

#endif /* BSDF_HH */