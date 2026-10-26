#include "parse.hh"

std::unique_ptr<Material> parse_material(std::ifstream& scene_file) {
    std::string material;
    scene_file >> material;

    Vec3 albedo;
    Vec3 reflectance;
    Vec3 emission;

    if (material == "DIFFUSE") {
        scene_file >> albedo.x >> albedo.y >> albedo.z;
        scene_file >> emission.x >> emission.y >> emission.z;
        return std::make_unique<Diffuse_material>(albedo, emission);
    } else if (material == "MIRROR") {
        scene_file >> reflectance.x >> reflectance.y >> reflectance.z;
        scene_file >> emission.x >> emission.y >> emission.z;
        return std::make_unique<Mirror_material>(reflectance, emission);
    } else if (material == "GLOSSY") {
        scene_file >> albedo.x >> albedo.y >> albedo.z;
        scene_file >> reflectance.x >> reflectance.y >> reflectance.z;
        scene_file >> emission.x >> emission.y >> emission.z;
        return std::make_unique<Glossy_material>(albedo, reflectance, emission);
    } else {
        std::cout << "Unrecognized material: " << material << std::endl;
    }
    
    return nullptr;
}

std::pair<double, Camera_state> parse_camera_keyframe(std::ifstream& scene_file, Camera_state previous) {
    double time;
    scene_file >> time;
    
    std::string keyword;
    scene_file >> keyword;

    Vec3 position;
    Vec3 target;
    Vec3 focus_at;

    Camera_state out = previous;

    if (keyword == "CAMERA_POSITION") {
        scene_file >> position.x >> position.y >> position.z;
        out.position = position;
    } else if (keyword == "CAMERA_TARGET") {
        scene_file >> target.x >> target.y >> target.z;
        out.target = target;
    } else if (keyword == "CAMERA_FOCUS_AT") {
        scene_file >> focus_at.x >> focus_at.y >> focus_at.z;
        out.focus_at = focus_at;
    } else if (keyword == "CAMERA_FIELD_OF_VIEW") {
        scene_file >> out.fov;
    } else if (keyword == "CAMERA_APERTURE_RADIUS") {
        scene_file >> out.aperture_radius;
    } else {
        std::cout << "Unrecognized keyframe keyword: " << keyword << std::endl;
        return std::pair<double, Camera_state>{};
    }

    return std::pair<double, Camera_state>{time, out};
}

void parse_scene_and_render(const char* scene_filename, const char* snapshot_filename) {

    std::cout << std::endl <<"[PARSE SCENE] " << scene_filename << std::endl;

    // Store settings
    int image_width, image_height;

    Renderer_settings renderer_settings;
    renderer_settings.snapshot_filename = snapshot_filename;
    
    Vec3 camera_position;
    Vec3 camera_target;
    double fov;
    double aperture_radius;
    Vec3 point_on_focus_plane;

    bool use_bvh;

    std::string output_filename;
    std::string obj_filename;

    Scene scene;

    std::ifstream scene_file(scene_filename);
    std::string keyword;

    std::vector<std::unique_ptr<Material>> materials;

    std::vector<std::pair<double, Camera_state>> camera_keyframes;
    double flythrough_fps = 60.0;
    double flythrough_length = 1.0;

    std::string render_mode = "DEFAULT"; // for lazy rendering

    while (scene_file >> keyword) {
        if (keyword == "#") { // skip comments
            std::string skip;
            std::getline(scene_file, skip);
            continue;
        }

        if (keyword == "IMAGE_DIMENSIONS") {
            scene_file >> image_width >> image_height;
        } else if (keyword == "RENDER_MODE") {
            scene_file >> render_mode;
        } else if (keyword == "GAMMA") {
            scene_file >> renderer_settings.gamma; // only for DEFAULT render mode
        } else if (keyword == "SAMPLES_PER_PIXEL") {
            scene_file >> renderer_settings.samples_per_pixel;
        } else if (keyword == "MAXIMUM_RAY_BOUNCES") {
            scene_file >> renderer_settings.max_bounces;
        } else if (keyword == "CAMERA_POSITION") {
            scene_file >> camera_position.x >> camera_position.y >> camera_position.z;
        } else if (keyword == "CAMERA_TARGET") {
            scene_file >> camera_target.x >> camera_target.y >> camera_target.z;
        } else if (keyword == "CAMERA_FOCUS_AT") {
            scene_file >> point_on_focus_plane.x >> point_on_focus_plane.y >> point_on_focus_plane.z;
        } else if (keyword == "CAMERA_FIELD_OF_VIEW") {
            scene_file >> fov;
        } else if (keyword == "CAMERA_APERTURE_RADIUS") {
            scene_file >> aperture_radius;
        } else if (keyword == "FLYTHROUGH_FPS") {
            scene_file >> flythrough_fps;
        } else if (keyword == "FLYTHROUGH_LENGTH") {
            scene_file >> flythrough_length;
        } else if (keyword == "CAMERA_KEYFRAME") {
            std::pair<double, Camera_state> keyframe;
            if (camera_keyframes.size() > 0) {
                keyframe = parse_camera_keyframe(scene_file, camera_keyframes.back().second);
            } else {
                Camera_state init; // assuming keyframes come AFTER camera initialization
                init.position = camera_position;
                init.target = camera_target;
                init.focus_at = point_on_focus_plane;
                init.fov = fov;
                init.aperture_radius = aperture_radius;
                keyframe = parse_camera_keyframe(scene_file, init);
            }
            camera_keyframes.push_back(keyframe);

        } else if (keyword == "USE_BASIC_ENVIRONMENT_LIGHT") {
            scene_file >> renderer_settings.use_basic_environment_light;
        } else if (keyword == "USE_BVH_ACCELERATION") { // only true for scene level BVH, not mesh level
            scene_file >> use_bvh;
        } else if (keyword == "SPHERE") {
            Vec3 position;
            double radius;
            
            scene_file >> position.x >> position.y >> position.z >> radius;

            auto sphere = std::make_unique<Sphere>(position, radius);
            sphere->set_material(parse_material(scene_file));
            scene.add_shape(std::move(sphere));

        } else if (keyword == "TRIANGLE") {
            Vec3 vertex_1, vertex_2, vertex_3;
            Vec3 colour;
            Vec3 emission;

            scene_file >> vertex_1.x >> vertex_1.y >> vertex_1.z;
            scene_file >> vertex_2.x >> vertex_2.y >> vertex_2.z;
            scene_file >> vertex_3.x >> vertex_3.y >> vertex_3.z;

            auto triangle = std::make_unique<Triangle>(vertex_1, vertex_2, vertex_3);
            triangle->set_material(parse_material(scene_file));
            scene.add_shape(std::move(triangle));

        } else if (keyword == "BOX") {
            Vec3 min, max;
            Vec3 rotation;
            Vec3 colour;
            Vec3 emission;

            scene_file >> min.x >> min.y >> min.z;
            scene_file >> max.x >> max.y >> max.z;
            scene_file >> rotation.x >> rotation.y >> rotation.z;

            auto box = std::make_unique<Box>(min, max, rotation);
            box->set_material(parse_material(scene_file));
            scene.add_shape(std::move(box));

        } else if (keyword == "MESH") {
            Vec3 position;
            Vec3 scale;
            Vec3 rotation;
            bool use_smooth_shading = false;
            
            scene_file >> obj_filename;

            if (obj_filename == "SMOOTH") {
                use_smooth_shading = true;
                scene_file >> obj_filename;
            }

            scene_file >> position.x >> position.y >> position.z;
            scene_file >> scale.x >> scale.y >> scale.z;
            scene_file >> rotation.x >> rotation.y >> rotation.z;

            auto mesh = std::make_unique<Mesh>(obj_filename.c_str(), position, scale, rotation, use_smooth_shading);
            mesh->set_material(parse_material(scene_file));
            scene.add_shape(std::move(mesh));

        } else if (keyword == "OUTPUT_FILE") {
            scene_file >> output_filename;
        } else if (keyword == "USE_NEXT_EVENT_ESTIMATION") {
            scene_file >> renderer_settings.use_nee;
        } else {
            std::cout << "Unrecognized keyword: " << keyword << std::endl;
        }
    }

    std::cout << "[PARSE SCENE] Info" << std::endl
              << "\tImage dimensions:          " << image_width << "x" << image_height << std::endl
              << "\tSamples per pixel:         " << renderer_settings.samples_per_pixel << std::endl
              << "\tMaximum ray bounces:       " << renderer_settings.max_bounces << std::endl
              << "\tUse next event estimation: " << (renderer_settings.use_nee ? "yes" : "no") << std::endl
              << "\tUse BVH acceleration:      " << (use_bvh ? "yes" : "no") << std::endl
              << "\tUse environment light:     " << (renderer_settings.use_basic_environment_light ? "yes" : "no") << std::endl
              << "\tNumber of shapes:          " << scene.m_shapes.size() << std::endl
              << "\tSnapshot file:             " << renderer_settings.snapshot_filename << std::endl;


    scene.m_use_acceleration_structure = use_bvh;
    if (use_bvh) {
        std::cout << "[PARSE SCENE] Building BVH" << std::endl;
        scene.build();
    }

    // tmp
    scene.m_bvh.save_to_disk("bvh.txt");
  
    if (render_mode == "NORMALS") {
        aperture_radius = 0.0;
    }

    Camera camera(camera_position, camera_target, point_on_focus_plane, image_width, image_height, fov, aperture_radius);
    Renderer renderer(scene, camera, renderer_settings);

    // Flythrough animation render
    if (camera_keyframes.size() > 0) {
        Camera_state init;
        init.position = camera_position;
        init.target = camera_target;
        init.focus_at = point_on_focus_plane;
        init.fov = fov;
        init.aperture_radius = aperture_radius;

        camera_keyframes.insert(camera_keyframes.begin(), std::pair<double, Camera_state>{0.0, init});
        renderer.render_flythrough(output_filename.c_str(), camera_keyframes, flythrough_fps, flythrough_length, true, render_mode);
        return;
    }

    // Static image render
    if (render_mode == "NORMALS") {
        renderer.render_normals(output_filename.c_str(), true);
    } else if (render_mode == "SHAPES") {
        renderer.render_shapes(output_filename.c_str(), true);
    } else if (render_mode == "PRIMITIVES") {
        renderer.render_primitives(output_filename.c_str(), true);
    } else if (render_mode == "DEFAULT") {
        Renderer_profile profile;
        renderer.render_slow(output_filename.c_str(), true, profile);
        std::cout << "--------------" << std::endl;
        std::cout << "Render profile" << std::endl;
        std::cout << "--------------" << std::endl;
        std::cout << "Total render time:             " << profile.total_time << "s" << std::endl;
        std::cout << "Average sample render time:    " << profile.average_sample_time << "s" << std::endl;
        std::cout << "Total ray intersections:       " << profile.total_ray_intersections << std::endl;
        std::cout << "Average intersections per ray: " << profile.average_ray_intersections << std::endl;
    } else {
        std::cout << "Unrecognized render mode: " << render_mode << std::endl;
    }
}

