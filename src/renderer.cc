#include "renderer.hh"

void Renderer::render_slow(const char* filename, bool write_preview) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    int samples_per_pixel = m_settings->samples_per_pixel;

    Path_integrator integrator(m_settings->max_bounces);
    Uniform_sampler sampler(67);

    Ray ray;
    Vec3 output_radiance; // Radiance will be compressed into 3 channels R, G, B

    for (int sample = 0; sample < samples_per_pixel; ++sample) {
        std::cout << "\r[RENDER] Rendering sample " << sample + 1 << " of " << samples_per_pixel << std::flush;

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                ray = m_camera->cast_ray(i, j, sampler.get_2d());            
                m_image_buffer.add_pixel_sample(
                    i, j, 
                    integrator.incoming_radiance(ray, *m_scene, sampler, 0)
                );
            }
        }

        if (write_preview) {
            m_image_buffer.save_image_raw("preview.raw", sample + 1);
        }
    }

    std::cout << std::endl << "[RENDER] Render complete!" << std::endl;
}