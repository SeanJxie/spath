#ifndef CAMERA_HH
#define CAMERA_HH

#include "vector.hh"
#include "ray.hh"

struct Camera {
    Camera(
        Vec3 position, 
        unsigned int width, 
        unsigned int height,
        double field_of_view,
        double aperature_radius
    ) : m_position(position), 
        m_width(width),
        m_height(height),
        m_aspect_ratio(static_cast<double>(height) / static_cast<double>(width)),
        m_pixel_step(1.0 / width) 
    {}

    Ray cast_ray(unsigned int i, unsigned int j, const Vec2& sample) const;

    Vec3 m_position;
    unsigned int m_width;
    unsigned int m_height;
    double m_aspect_ratio;
    double m_pixel_step;
};


#endif /* CAMERA_HH */