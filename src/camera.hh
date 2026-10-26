#ifndef CAMERA_HH
#define CAMERA_HH

#include "vector.hh"
#include "ray.hh"
#include "transform.hh"
#include "sample.hh"

// Represent some animatable camera states
// we omit "meta" parameters like width and height
struct Camera_state {
    Vec3 position;
    Vec3 target;
    Vec3 focus_at;
    double fov;
    double aperture_radius;
};

struct Camera {
    Camera() {};
    Camera(
        Vec3 position, 
        Vec3 target,
        Vec3 focus_at,
        unsigned int width, 
        unsigned int height,
        double field_of_view,
        double aperture_radius
    ) : m_position(position), 
        m_target(target),
        m_focus_at(focus_at),
        m_width(width),
        m_height(height),
        m_fov(field_of_view),
        m_aperture_radius(aperture_radius),
        m_aspect_ratio(static_cast<double>(height) / static_cast<double>(width))
    {
        m_focus_distance = (m_position - m_focus_at).length();

        // Locate the center of the top left pixel (scaled by FOV) of the image plane as (0, 0)
        // Then we can get to any image pixel (i, j) by adding j * horizontal and i * vertical 
        // steps to that top left vector
        double half_width = std::tan(0.5 * field_of_view * DEGREE_TO_RADIAN);
        m_pixel_step = 2.0 * half_width / m_width;
        m_top_left_image_plane = Vec3{-half_width, -half_width * m_aspect_ratio, 1.0};

        // Construct camera transform
        m_local_to_world = look_at_transform(position, target, Vec3{0.0, -1.0, 0.0});
    }

    void set_state(Camera_state state) {
        m_position = state.position;
        m_local_to_world = look_at_transform(state.position, state.target, Vec3{0.0, -1.0, 0.0});
        m_focus_distance = (state.focus_at - state.position).length();

        // Modify internals according to new fov
        double half_width = std::tan(0.5 * state.fov * DEGREE_TO_RADIAN);
        m_pixel_step = 2.0 * half_width / m_width;
        m_top_left_image_plane = Vec3{-half_width, -half_width * m_aspect_ratio, 1.0};

        m_aperture_radius = state.aperture_radius;
    }

    Camera_state get_state() const {
        Camera_state out;
        out.position = m_position;
        out.focus_at = m_focus_at;
        out.target = m_target;
        out.aperture_radius = m_aperture_radius;
        out.fov = m_fov;

        return out;
    }

    Ray cast_ray(unsigned int i, unsigned int j, const Vec2& sample_pixel, const Vec2& sample_lens) const;

    Vec3 m_position;
    Vec3 m_focus_at;
    Vec3 m_target;
    double m_fov;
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