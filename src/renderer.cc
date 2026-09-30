#include "renderer.hh"

void Renderer::render_slow(const char* filename) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;
    
    Ray r;
    Vec3 output_radiance; // Radiance will be compressed into 3 channels R, G, B
    
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {

            r = m_camera.cast_ray(i, j);
            output_radiance = Vec3{0.0, 0.0, 0.0};
            
            ShapeIntersection intersection;
            if (m_scene.intersect(r, intersection)) {
                Vec3 col = intersection.shape->get_colour();
            }

            m_image_buffer.write_pixel(i, j, 
                static_cast<int>(std::round(output_radiance.x)),
                static_cast<int>(std::round(output_radiance.y)),
                static_cast<int>(std::round(output_radiance.z))
            );
        }
    }

    //m_image_buffer.save_image_png(filename);
}