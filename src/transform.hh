#ifndef TRANSFORM_HH
#define TRANSFORM_HH

#include <cmath>

#include "matrix.hh"
#include "vector.hh"
#include "ray.hh"
#include "const.hh"

// Affine transformation f(x)=Ax+b
struct Transform {
    Mat3 linear;
    Vec3 offset;

    // Combine tranforms
    // Given f(x)= Ax+b, g(x) = Cx+d, thus
    //  f(g(x)) = A(Cx+d)+b = ACx+(Ad+b)
    Transform operator*(const Transform& o) const {
        return Transform{
            linear * o.linear,
            linear * o.offset + offset
        };
    }

    Vec3 operator()(const Vec3& v) const {
        return linear * v + offset;
    }

    // Don't need to apply offset to a direction
    Ray operator()(const Ray& r) const {
        return Ray{linear * r.origin + offset, linear * r.direction};
    }
    
    Transform inverse() const {
        return Transform{
            linear.inverse(), 
            linear.inverse() * offset * -1.0
        };
    };
};

Transform identity_transform();
Transform scale_transform(const Vec3& s);
// XYZ Tait-Bryan rotation, CCW, in degrees
Transform rotate_transform(const Vec3& r);
Transform translate_transform(const Vec3& t);

#endif /* TRANSFORM_HH */