#ifndef MATRIX_HH
#define MATRIX_HH

#include "vector.hh"

struct Mat3 {
    double x11, x12, x13,
           x21, x22, x23,
           x31, x32, x33;

    Mat3 operator+(const Mat3& o) const {
        return Mat3{
            x11 + o.x11, x12 + o.x12, x13 + o.x13,
            x21 + o.x21, x22 + o.x22, x23 + o.x23,
            x31 + o.x31, x32 + o.x32, x33 + o.x33
        };
    }

    Mat3 operator-(const Mat3& o) const {
        return Mat3{
            x11 - o.x11, x12 - o.x12, x13 - o.x13,
            x21 - o.x21, x22 - o.x22, x23 - o.x23,
            x31 - o.x31, x32 - o.x32, x33 - o.x33
        };
    }

    // right mult
    Vec3 operator*(const Vec3& o) const {
        return Vec3{
            x11 * o.x + x12 * o.y + x13 * o.z,
            x21 * o.x + x22 * o.y + x23 * o.z,
            x31 * o.x + x32 * o.y + x33 * o.z
        };
    }

    // right mult
    Mat3 operator*(const Mat3& o) const {
        return Mat3{
            x11 * o.x11 + x12 * o.x21 + x13 * o.x31, // 11
            x11 * o.x12 + x12 * o.x22 + x13 * o.x32, // 12
            x11 * o.x13 + x12 * o.x23 + x13 * o.x33, // 13

            x21 * o.x11 + x22 * o.x21 + x23 * o.x31, // 21
            x21 * o.x12 + x22 * o.x22 + x23 * o.x32, // 22
            x21 * o.x13 + x22 * o.x23 + x23 * o.x33, // 23

            x31 * o.x11 + x32 * o.x21 + x33 * o.x31, // 31
            x31 * o.x12 + x32 * o.x22 + x33 * o.x32, // 32
            x31 * o.x13 + x32 * o.x23 + x33 * o.x33, // 33
        };
    }

    Mat3 transpose() const {
        return Mat3{
            x11, x21, x31,
            x12, x22, x32,
            x13, x23, x33
        };
    }

    Mat3 inverse() const {
        double det = x11 * (x22 * x33 - x23 * x32) -
                     x12 * (x21 * x33 - x23 * x31) +
                     x13 * (x21 * x32 - x22 * x31);

        double inv_det = 1.0 / det;

        return Mat3{
            (x22 * x33 - x23 * x32) * inv_det,
            (x13 * x32 - x12 * x33) * inv_det,
            (x12 * x23 - x13 * x22) * inv_det,

            (x23 * x31 - x21 * x33) * inv_det,
            (x11 * x33 - x13 * x31) * inv_det,
            (x13 * x21 - x11 * x23) * inv_det,

            (x21 * x32 - x22 * x31) * inv_det,
            (x12 * x31 - x11 * x32) * inv_det,
            (x11 * x22 - x12 * x21) * inv_det
        };
    };
};

std::ostream& operator<<(std::ostream& stream, const Mat3& m);

#endif /* MATRIX_HH */