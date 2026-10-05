#include "sample.hh"

Vec2 map_to_unit_disk(const Vec2& sample) {
    // Straight from PBRT...
    // https://www.pbr-book.org/4ed/Sampling_Algorithms/Sampling_Multidimensional_Functions

    Vec2 offset = sample * 2.0 - Vec2{1.0, 1.0};
    if (offset.x == 0.0 && offset.y == 0.0) {
        return Vec2{0.0, 0.0};
    }

    double theta, r;
    if (std::abs(offset.x) > std::abs(offset.y)) {
        r = offset.x;
        theta = PI * 0.25 * (offset.y / offset.x);
    } else {
        r = offset.y;
        theta = PI * 0.5 - PI * 0.25 * (offset.x / offset.y);
    }

    return Vec2{std::cos(theta), std::sin(theta)} * r;
}


Vec2 map_to_unit_triangle(const Vec2& sample) {
    // From: 
    // https://www.pbr-book.org/3ed-2018/Monte_Carlo_Integration/2D_Sampling_with_Multidimensional_Transformations
    // But in the 3ed, not the 4ed, guess they decided it wasn't useful?

    double sqrt_sample_x = std::sqrt(sample.x);
    return Vec2{1.0 - sqrt_sample_x, sample.y * sqrt_sample_x};
}

Vec3 map_to_cosine_weighted_unit_hemisphere(const Vec2& sample) {
    // Also from:
    // https://www.pbr-book.org/4ed/Sampling_Algorithms/Sampling_Multidimensional_Functions
    Vec2 disk_sample = map_to_unit_disk(sample);

    return Vec3{
        disk_sample.x, 
        disk_sample.y,
        std::sqrt(std::max(0.0, 1.0 - disk_sample.x * disk_sample.x - disk_sample.y * disk_sample.y))
    };
}

Vec3 map_to_unit_sphere(const Vec2& sample) {
    // Also from:
    // https://www.pbr-book.org/4ed/Sampling_Algorithms/Sampling_Multidimensional_Functions
    double z = 1.0 - 2.0 * sample.x;
    double phi = 2.0 * PI * sample.y;
    double r = std::sqrt(std::max(0.0, 1.0 - z * z));

    return Vec3{r * std::cos(phi), r * std::sin(phi), z};
}

Vec3 map_to_unit_cube(const Vec2& sample) {
    // Much more intuitive. Just choose a face and sample [0, 1)^2.

    double face_sample = 6.0 * sample.x;
    int face_choice = static_cast<int>(face_sample);
    
    double u = face_sample - face_choice;
    double v = sample.y;

    switch (face_choice) {
        case 0:  return Vec3{1.0,   u,   v}; // +x
        case 1:  return Vec3{0.0,   u,   v}; // -y
        case 2:  return Vec3{  u, 1.0,   v}; // +y
        case 3:  return Vec3{  u, 0.0,   v}; // -y
        case 4:  return Vec3{  u,   v, 1.0}; // +z
        default: return Vec3{  u,   v, 0.0}; // -z
    }
}
