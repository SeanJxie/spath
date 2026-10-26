#include "renderer.hh"

void Renderer::write_snapshot(const Renderer_snapshot_metadata& snapshot, double gamma) const {
    // Currently, unused snapshot.time
    
    std::vector<uint8_t> rgb8_data = m_image_buffer.to_rgb8(snapshot.samples, gamma);
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    std::ofstream snapshot_file(m_settings->snapshot_filename, std::ios::binary);

    snapshot_file.write(
        reinterpret_cast<const char*>(rgb8_data.data()),
        rgb8_data.size()
    );

    snapshot_file.close();
}


void Renderer::render_slow(const char* filename, bool write_snapshots, Renderer_profile& profile) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    int samples_per_pixel = m_settings->samples_per_pixel;
    const char* preview_filename = m_settings->snapshot_filename;

    Path_integrator integrator(m_settings->max_bounces, m_settings->use_nee, m_settings->use_basic_environment_light);
    Uniform_sampler sampler(67);

    Ray ray;
    Vec3 output_radiance; // Radiance will be compressed into 3 channels R, G, B

    auto start_time = std::chrono::steady_clock::now();

    for (int sample = 0; sample < samples_per_pixel; ++sample) {
        std::cout << "\r[RENDER] Rendering sample " << sample + 1 << " of " << samples_per_pixel << std::flush;

        auto sample_start_time = std::chrono::steady_clock::now();

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                ray = m_camera->cast_ray(i, j, sampler.get_2d(), sampler.get_2d());            
                m_image_buffer.add_pixel_sample(
                    i, j, 
                    integrator.li_iterative(ray, *m_scene, sampler, profile)
                );
            }
        }

        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> sample_time = now - sample_start_time;

        profile.average_sample_time += sample_time.count();

        if (write_snapshots) {
            Renderer_snapshot_metadata snapshot;
            snapshot.time = sample_time.count();
            snapshot.samples = sample + 1;
            write_snapshot(snapshot, m_settings->gamma);
        }
    }

    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed_time = now - start_time;
    profile.total_time = elapsed_time.count();

    // "normalize" the cummulated values to obtain averages
    profile.average_sample_time /= samples_per_pixel;
    profile.average_ray_intersections = static_cast<double>(profile.total_ray_intersections) / (width * height * samples_per_pixel);

    std::cout << std::endl;

    m_image_buffer.save_image_png(filename, samples_per_pixel, m_settings->gamma);
}

void Renderer::render_flythrough(
    const char* filename,
    std::vector<std::pair<double, Camera_state>> camera_keyframes,
    double framerate, double length, bool write_preview, std::string render_mode
) {
    
    double time_step = 1.0 / framerate;
    int frame = 0;

    for (double t = 0.0; t < length; t += time_step) {
        
        std::cout << "[RENDER] Frame " << frame + 1 <<  ", t = " << t << "s" << std::endl;

        // Locate interval and interpolate camera state
        Camera_state camera_t;
        
        // Clamp t outside of keyframe range
        if (t < camera_keyframes.front().first) {
            camera_t = camera_keyframes.front().second;
        } else if (t > camera_keyframes.back().first) {
            camera_t = camera_keyframes.back().second;
        } else {
            for (int i = 0; i < camera_keyframes.size() - 1; ++i) {
                Camera_state camera_start;
                Camera_state camera_end;

                double t_start = camera_keyframes[i].first;
                double t_end = camera_keyframes[i + 1].first;
                
                // Capture t when t in [time[i], time[i+1])
                if (t_start <= t && t < t_end) {
                    
                    // Normalize t to [0, 1)
                    double u = (t - t_start) / (t_end - t_start);

                    // Interpolate
                    camera_start = camera_keyframes[i].second;
                    camera_end = camera_keyframes[i + 1].second;

                    camera_t.position = camera_start.position * (1.0 - u) + camera_end.position * u;
                    camera_t.target = camera_start.target * (1.0 - u) + camera_end.target * u;
                    camera_t.focus_at = camera_start.focus_at * (1.0 - u) + camera_end.focus_at * u;
                    camera_t.fov = camera_start.fov * (1.0 - u) + camera_end.fov * u;
                    camera_t.aperture_radius = camera_start.aperture_radius * (1.0 - u) + camera_end.aperture_radius * u;
                }
            }
        }

        // Render scene using camera_t
        m_camera->set_state(camera_t);
        
        std::string frame_filename(filename);
        size_t delim = frame_filename.rfind('.');
        frame_filename.insert(delim, "_" + std::to_string(frame));

        if (render_mode == "DEFAULT") {
            Renderer_profile profile;
            render_slow(frame_filename.c_str(), write_preview, profile);
        } else if (render_mode == "NORMALS") {
            render_normals(frame_filename.c_str(), write_preview);
        } else if (render_mode == "SHAPES") {
            render_shapes(frame_filename.c_str(), write_preview);
        } else if (render_mode == "PRIMITIVES") {
            render_primitives(frame_filename.c_str(), write_preview);
        } 

        m_image_buffer.clear();
        ++frame;
    }
}

void Renderer::render_normals(const char* filename, bool write_snapshots) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    Uniform_sampler sampler(67);

    auto start_time = std::chrono::high_resolution_clock::now();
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

    if (write_snapshots) {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_time = now - start_time;

        Renderer_snapshot_metadata snapshot;
        snapshot.time = elapsed_time.count();
        snapshot.samples = 1;
        write_snapshot(snapshot, 1.0);
    }

    m_image_buffer.save_image_png(filename, 1, 1.0);
}

void Renderer::render_shapes(const char* filename, bool write_snapshots) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    Uniform_sampler sampler(67);

    std::unordered_map<const Shape*, Vec3> shape_to_colour;

    auto start_time = std::chrono::high_resolution_clock::now();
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

    if (write_snapshots) {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_time = now - start_time;

        Renderer_snapshot_metadata snapshot;
        snapshot.time = elapsed_time.count();
        snapshot.samples = 1;
        write_snapshot(snapshot, 1.0);
    }

    m_image_buffer.save_image_png(filename, 1, 1.0);
}

void Renderer::render_primitives(const char* filename, bool write_snapshots) {
    int width = m_image_buffer.m_width;
    int height = m_image_buffer.m_height;

    Ray ray;
    Shape_intersection isect;
    const Shape* hit_shape;

    Uniform_sampler sampler(67);

    std::unordered_map<unsigned long, Vec3> primitive_uid_to_colour;

    auto start_time = std::chrono::high_resolution_clock::now();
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

    if (write_snapshots) {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_time = now - start_time;

        Renderer_snapshot_metadata snapshot;
        snapshot.time = elapsed_time.count();
        snapshot.samples = 1;
        write_snapshot(snapshot, 1.0);
    }

    m_image_buffer.save_image_png(filename, 1, 1.0);
}
