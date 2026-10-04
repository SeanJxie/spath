#include "transform.hh"

Transform identity_transform() {
    return Transform{
        Mat3{
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        },
        Vec3{0, 0, 0}
    };
}

Transform scale_transform(const Vec3& s) {
    return Transform{
        Mat3{
            s.x,   0,   0,
              0, s.y,   0,
              0,   0, s.z
        },
        Vec3{0, 0, 0}
    };
}

Transform rotate_transform(const Vec3& r) {
    Vec3 rr = r * DEGREE_TO_RADIAN;

    double cos_x = std::cos(rr.x);
    double sin_x = std::sin(rr.x);

    double cos_y = std::cos(rr.y);
    double sin_y = std::sin(rr.y);

    double cos_z = std::cos(rr.z);
    double sin_z = std::sin(rr.z);

    Mat3 x_rotate{
        1,     0,      0,
        0, cos_x, -sin_x,
        0, sin_x,  cos_x
    };

    Mat3 y_rotate{
        cos_y, 0, sin_y,
            0, 1,     0,
       -sin_y, 0, cos_y
    };

    Mat3 z_rotate{
        cos_z, -sin_z, 0,
        sin_z,  cos_z, 0,
            0,      0, 1
    };

    return Transform{
        z_rotate * y_rotate * x_rotate, // apply X, then Y, then Z rotations
        Vec3{0, 0, 0}
    };
}

Transform translate_transform(const Vec3& t) {
    return Transform{
        Mat3{
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        },
        Vec3{t.x, t.y, t.z}
    };
}
