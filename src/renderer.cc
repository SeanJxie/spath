#include "renderer.hh"

void Renderer::render_slow(const char* filename) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Path_integrator integrator;
    Uniform_sampler sampler(67);

    Ray ray;
    Vec3 output_radiance; // Radiance will be compressed into 3 channels R, G, B

    for (int i = 0; i < height; ++i) {
        std::cout << "[RENDERER] Rendering scanline: " << i + 1 << std::endl;
        for (int j = 0; j < width; ++j) {

            output_radiance = Vec3{0.0, 0.0, 0.0};
            for (int k = 0; k < m_samples_per_pixel; ++k) {
                ray = m_camera.cast_ray(i, j, sampler.get_2d());            
                output_radiance = output_radiance + integrator.incoming_radiance(ray, m_scene, sampler);
            }

            output_radiance = output_radiance * (1.0 / m_samples_per_pixel);

            m_image_buffer.write_pixel(i, j, 
                static_cast<int>(std::round(255.0 * output_radiance.x)),
                static_cast<int>(std::round(255.0 * output_radiance.y)),
                static_cast<int>(std::round(255.0 * output_radiance.z))
            );
        }
    }

    m_image_buffer.save_image_png(filename);
}