#include "renderer.hh"

void Renderer::render_slow(const char* filename, bool write_preview) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    int samples_per_pixel = m_settings->samples_per_pixel;
    const char* preview_filename = m_settings->preview_filename;

    Path_integrator integrator(m_settings->max_bounces, m_settings->use_nee, m_settings->use_basic_environment_light);
    Uniform_sampler sampler(67);

    Ray ray;
    Vec3 output_radiance; // Radiance will be compressed into 3 channels R, G, B

    auto start_time = std::chrono::high_resolution_clock::now();

    for (int sample = 0; sample < samples_per_pixel; ++sample) {
        std::cout << "\r[RENDER] Rendering sample " << sample + 1 << " of " << samples_per_pixel << std::flush;

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                ray = m_camera->cast_ray(i, j, sampler.get_2d(), sampler.get_2d());            
                m_image_buffer.add_pixel_sample(
                    i, j, 
                    integrator.li_iterative(ray, *m_scene, sampler)
                    //integrator.li_recursive(ray, *m_scene, sampler, 0)
                );
            }
        }

        if (write_preview) {
            m_image_buffer.save_image_raw(preview_filename, sample + 1);
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed_time = end_time - start_time; // seconds

    std::cout << std::endl << "[RENDER] Render finished in " << elapsed_time.count() << " seconds." << std::endl;
}

void Renderer::render_normals(const char* filename, bool write_preview) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    const char* preview_filename = m_settings->preview_filename;

    Uniform_sampler sampler(67);

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            ray = m_camera->cast_ray(i, j, VEC2_ZERO, VEC2_ZERO);
            
            if (m_scene->intersect(ray, isect)) {
                hit_shape = isect.get_shape();

                // Map normals from [-1, 1] to [0, 1]
                m_image_buffer.add_pixel_sample(i, j, (isect.normal + VEC3_ONE) * 0.5);
            }
        }
    }

    if (write_preview) {
        m_image_buffer.save_image_raw(preview_filename, 1.0);
    }

    m_image_buffer.save_image_png(filename);
}

void Renderer::render_shapes(const char* filename, bool write_preview) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    const char* preview_filename = m_settings->preview_filename;

    Uniform_sampler sampler(67);

    std::unordered_map<const Shape*, Vec3> shape_to_colour;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            ray = m_camera->cast_ray(i, j, VEC2_ZERO, VEC2_ZERO);
            
            if (m_scene->intersect(ray, isect)) {
                hit_shape = isect.get_shape();

                // If not already existent, update colour map
                shape_to_colour.try_emplace(hit_shape, Vec3{sampler.get_1d(), sampler.get_1d(), sampler.get_1d()});

                m_image_buffer.add_pixel_sample(i, j, shape_to_colour[hit_shape]);
            }
        }
    }

    if (write_preview) {
        m_image_buffer.save_image_raw(preview_filename, 1.0);
    }

    m_image_buffer.save_image_png(filename);
}

void Renderer::render_primitives(const char* filename, bool write_preview) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    const char* preview_filename = m_settings->preview_filename;

    Uniform_sampler sampler(67);

    std::unordered_map<unsigned long, Vec3> primitive_uid_to_colour;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            ray = m_camera->cast_ray(i, j, VEC2_ZERO, VEC2_ZERO);
            
            if (m_scene->intersect(ray, isect)) {
                hit_shape = isect.get_shape();

                // If not already existent, update colour map
                // Use isect.get_primitive_uid() instead of 
                // hit_shape->m_uid since that does not include 
                // mesh triangles
                primitive_uid_to_colour.try_emplace(
                    isect.get_primitive_uid(), 
                    Vec3{sampler.get_1d(), sampler.get_1d(), sampler.get_1d()}
                );

                m_image_buffer.add_pixel_sample(i, j, primitive_uid_to_colour[isect.get_primitive_uid()]);
            }
        }
    }

    if (write_preview) {
        m_image_buffer.save_image_raw(preview_filename, 1.0);
    }

    m_image_buffer.save_image_png(filename);
}
