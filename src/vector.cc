#include "vector.hh"

std::ostream& operator<<(std::ostream& stream, const Vec2& v) {
    stream << v.x << " " << v.y;
    return stream;
}

std::ostream& operator<<(std::ostream& stream, const Vec3& v) {
    stream << v.x << " " << v.y << " " << v.z;
    return stream;
}