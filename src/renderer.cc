#include "renderer.hh"


void Renderer::render_slow(const char* filename) {
    int i, j;
    int ht = m_image_buffer.m_height;
    int wt = m_image_buffer.m_width;
    Ray r;
    
    for (i = 0; i < ht; ++i) {
        for (j = 0; j < wt; ++j) {
            r = m_camera.cast_ray(i, j);
            ShapeIntersection intersection;

            if (m_scene.intersect(r, intersection)) {
                Vec3 col = intersection.shape->get_colour();
                m_image_buffer.write_pixel(i, j, static_cast<int>(col.x), static_cast<int>(col.y), static_cast<int>(col.z));
            }
        }
    }

    m_image_buffer.save_image_png(filename);
}