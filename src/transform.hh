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
    
    Vec3 on_direction(const Vec3& d) const {
        return linear * d;
    }

    Transform inverse() const {
        return Transform{
            linear.inverse(), 
            linear.inverse() * offset.neg()
        };
    };
};

Transform identity_transform();
Transform scale_transform(const Vec3& s);
// XYZ Tait-Bryan rotation, CCW, in degrees
Transform rotate_transform(const Vec3& r);
Transform translate_transform(const Vec3& t);
Transform look_at_transform(const Vec3& position, const Vec3& target, const Vec3& up_world);

#endif /* TRANSFORM_HH */