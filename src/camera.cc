#include "camera.hh"

Ray Camera::cast_ray(unsigned int i, unsigned int j, const Vec2& sample) const {
    // Locate the center of the top left pixel of the image plane as (0, 0)
    // Then we can get to any (i, j) by adding j * horizontal and i * vertical 
    // steps to that top left vector

    Vec3 top_left_image_plane = Vec3{-0.5, -0.5 * m_aspect_ratio, 1};

    Vec3 pixel_sample = top_left_image_plane + Vec3{
        (j + sample.x) * m_pixel_step,
        (i + sample.y) * m_pixel_step,
        0
    };

    Ray ray_towards_pixel = Ray{Vec3{0, 0, 0}, pixel_sample.normalized()};

    // Map to world space
    return m_local_to_world(ray_towards_pixel);
}