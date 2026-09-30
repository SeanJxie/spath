#include "camera.hh"


Ray Camera::cast_ray(unsigned int i, unsigned int j) const {
    // Locate the center of the top left pixel of the image plane as (0, 0)
    // Then we can get to any (i, j) by adding j * horizontal and i * vertical 
    // steps to that top left vector

    Vec3 top_left_image_plane = Vec3{-0.5, -0.5 * m_aspect_ratio, 1};
    Vec3 top_left_pixel = top_left_image_plane + Vec3{0.5 * m_pixel_step, 0.5 * m_pixel_step, 0};
    Vec3 pixel_ij = top_left_pixel + Vec3{j * m_pixel_step, i * m_pixel_step, 0};

    Ray ray_towards_pixel = Ray{Vec3{0, 0, 0}, pixel_ij.normalized()};

    return ray_towards_pixel;
}