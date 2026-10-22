#ifndef VECTOR_HH
#define VECTOR_HH

#include <cmath>
#include <iostream>

#include "const.hh"

struct Vec2 {
    double x, y;

    Vec2 operator+(const Vec2& o) const {
        return Vec2{x + o.x, y + o.y};
    }

    Vec2 operator-(const Vec2& o) const {
        return Vec2{x - o.x, y - o.y};
    }

    Vec2 operator*(double o) const {
        return Vec2{x * o, y * o};
    }
};

struct Vec3 {
    double x, y, z;

    Vec3 operator+(const Vec3& o) const {
        return Vec3{x + o.x, y + o.y, z + o.z};
    }

    Vec3 operator-(const Vec3& o) const {
        return Vec3{x - o.x, y - o.y, z - o.z};
    }

    Vec3 operator*(double o) const {
        return Vec3{x * o, y * o, z * o};
    }

    Vec3 operator*(const Vec3& o) const {
        return Vec3{x * o.x, y * o.y, z * o.z};
    }

    bool operator==(const Vec3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }

    bool operator!=(const Vec3& o) const {
        return x != o.x || y != o.y || z != o.z;
    }

    Vec3 neg() const {
        return Vec3{-x, -y, -z};
    }

    bool approx(const Vec3& o) const {
        return std::abs(x - o.x) < EPSILON && std::abs(y - o.y) < EPSILON && std::abs(z - o.z) < EPSILON;
    }

    double dot(const Vec3& o) const {
        return x * o.x + y * o.y + z * o.z;
    }

    Vec3 cross(const Vec3& o) const {
        return Vec3{
            y * o.z - z * o.y,
            z * o.x - x * o.z,
            x * o.y - y * o.x
        };
    }

    double length() const {
        return sqrt(x * x + y * y + z * z);
    }

    double length_squared() const {
        return x * x + y * y + z * z;
    }

    Vec3 normalized() const {
        double inv_length = 1.0 / this->length();
        return Vec3{
            x * inv_length, 
            y * inv_length, 
            z * inv_length
        };
    }

    Vec3 reflect(Vec3 normal) const {
        return *this - normal * 2.0 * this->dot(normal);
    }
};

const Vec2 VEC2_ZERO = Vec2{0.0, 0.0};
const Vec3 VEC3_ZERO = Vec3{0.0, 0.0, 0.0};
const Vec3 VEC3_ONE  = Vec3{1.0, 1.0, 1.0};

std::ostream& operator<<(std::ostream& stream, const Vec2& v);
std::ostream& operator<<(std::ostream& stream, const Vec3& v);

#endif /* VECTOR_HH */