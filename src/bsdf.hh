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
};

struct Bsdf {
    // Inputs and outputs should be in world space

    // For when we have an outgoing direction, and we want the BSDF to sample an incoming direction
    // and give a value for that chosen direction
    virtual Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const = 0; 

    // For when we already know the incoming direction, we just want to know the value of the BSDF
    // given the in and out directions
    virtual Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const = 0; 

    virtual ~Bsdf() = default;
};

struct Lambertian_bsdf : public Bsdf {
    Lambertian_bsdf(const Vec3& albedo) : m_albedo(albedo) {};
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const;
    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const; 

    Vec3 m_albedo; 
};


struct Mirror_bsdf : public Bsdf {
    Mirror_bsdf() {};
    Bsdf_sample sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const;
    Vec3 value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const; 
};

#endif /* BSDF_HH */