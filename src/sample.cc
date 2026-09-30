#include "sample.hh"

Vec2 map_to_disk(const Vec2& sample) {
    // Straight from PBRT...
    // https://www.pbr-book.org/3ed-2018/Monte_Carlo_Integration/2D_Sampling_with_Multidimensional_Transformations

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

Vec3 map_to_cosine_weighted_hemisphere(const Vec2& sample) {
    Vec2 disk_sample = map_to_disk(sample);

    return Vec3{
        disk_sample.x, 
        disk_sample.y,
        std::sqrt(std::max(0.0, 1.0 - disk_sample.x * disk_sample.x - disk_sample.y * disk_sample.y))
    };
}