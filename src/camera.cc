#include "camera.hh"

Ray Camera::cast_ray(unsigned int i, unsigned int j, const Vec2& sample_pixel, const Vec2& sample_lens) const {

    Vec3 pixel_sample = m_top_left_image_plane + Vec3{
        (j + sample_pixel.x) * m_pixel_step,
        (i + sample_pixel.y) * m_pixel_step,
        0
    };

    Vec3 point_of_focus = pixel_sample * m_focus_distance;

    // Thin lens approximation
    Vec2 lens_sample = map_to_unit_disk(sample_lens) * m_aperture_radius;
    Vec3 origin = Vec3{lens_sample.x, lens_sample.y, 0.0};
    Vec3 direction = (point_of_focus - origin).normalized();

    // Map to world space
    return m_local_to_world(Ray{origin, direction});
}