#ifndef CAMERA_HH
#define CAMERA_HH

#include "vector.hh"
#include "ray.hh"
#include "transform.hh"
#include "sample.hh"

struct Camera {
    Camera(
        Vec3 position, 
        Vec3 target,
        unsigned int width, 
        unsigned int height,
        double field_of_view,
        double aperture_radius,
        double focus_distance
    ) : m_position(position), 
        m_width(width),
        m_height(height),
        m_aperture_radius(aperture_radius),
        m_focus_distance(focus_distance),
        m_aspect_ratio(static_cast<double>(height) / static_cast<double>(width))
    {
        // Locate the center of the top left pixel (scaled by FOV) of the image plane as (0, 0)
        // Then we can get to any image pixel (i, j) by adding j * horizontal and i * vertical 
        // steps to that top left vector
        double half_width = std::tan(0.5 * field_of_view * DEGREE_TO_RADIAN);
        m_pixel_step = 2.0 * half_width / m_width;
        m_top_left_image_plane = Vec3{-half_width, -half_width * m_aspect_ratio, 1.0};

        // Construct camera transform
        m_local_to_world = look_at_transform(position, target, Vec3{0.0, -1.0, 0.0});
    }

    Ray cast_ray(unsigned int i, unsigned int j, const Vec2& sample_pixel, const Vec2& sample_lens) const;

    Vec3 m_position;
    unsigned int m_width;
    unsigned int m_height;
    double m_aperture_radius;
    double m_focus_distance;
    double m_aspect_ratio;
    double m_pixel_step;
    Vec3 m_top_left_image_plane;

    // This will modify ray direction and position
    Transform m_local_to_world;
};


#endif /* CAMERA_HH */