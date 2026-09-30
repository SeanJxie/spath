#ifndef BSDF_HH
#define BSDF_HH

#include <cmath>

#include "const.hh"
#include "vector.hh"
#include "shape.hh"
#include "sample.hh"
#include "basis.hh"

struct Bsdf_sample {
    // Radiance is INCOMING, but since rays come FROM the camera, this is really the new direction after ray intersection
    Vec3 incoming_direction;
    Vec3 bsdf_value;
    double incoming_direction_pdf;
};

struct Bsdf {
    virtual Bsdf_sample sample(
        const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
    ) const = 0; 
};

struct Lambertian_bsdf : public Bsdf {
    Bsdf_sample sample(
        const Vec3& outgoing_direction, const ShapeIntersection& intersection, const Vec2& sample
    ) const;

    Vec3 m_albedo; 
};

#endif /* BSDF_HH */