#include <iostream>
#include <random>
#include <fstream>
#include <chrono>

#include "camera.hh"
#include "renderer.hh"
#include "sample.hh"

void parse_scene_and_render(const char* scene_filename, const char* preview_filename) {

    std::cout << std::endl <<"[PARSE SCENE] " << scene_filename << std::endl;

    // Store settings
    int image_width, image_height;

    Renderer_settings renderer_settings;
    renderer_settings.preview_filename = preview_filename;
    
    Vec3 camera_position;
    double fov;
    double aperture_radius;

    bool use_bvh;

    std::string output_filename;

    Scene scene;

    std::ifstream scene_file(scene_filename);
    std::string keyword;

    std::vector<std::unique_ptr<Material>> materials;

    // Uniform_sampler sampler(6767);

    while (scene_file >> keyword) {
        if (keyword == "IMAGE_DIMENSIONS") {
            scene_file >> image_width >> image_height;
        } else if (keyword == "SAMPLES_PER_PIXEL") {
            scene_file >> renderer_settings.samples_per_pixel;
        } else if (keyword == "MAXIMUM_RAY_BOUNCES") {
            scene_file >> renderer_settings.max_bounces;
        } else if (keyword == "CAMERA_POSITION") {
            scene_file >> camera_position.x >> camera_position.y >> camera_position.z;
        } else if (keyword == "CAMERA_FIELD_OF_VIEW") {
            scene_file >> fov;
        } else if (keyword == "CAMERA_APERTURE_RADIUS") {
            scene_file >> aperture_radius;
        } else if (keyword == "USE_BVH_ACCELERATION") {
            scene_file >> use_bvh;
        } else if (keyword == "SPHERE") {
            Vec3 position;
            Vec3 colour;
            Vec3 emission;
            double radius;
            scene_file >> position.x >> position.y >> position.z >> radius;
            scene_file >> colour.x >> colour.y >> colour.z;
            scene_file >> emission.x >> emission.y >> emission.z;
            auto sphere = std::make_unique<Sphere>(position, radius);
            auto material = std::make_unique<Diffuse_material>(colour, emission);
            sphere->set_material(std::move(material));
            scene.add_shape(std::move(sphere));
        } else if (keyword == "TRIANGLE") {
            Vec3 vertex_1, vertex_2, vertex_3;
            Vec3 colour;
            Vec3 emission;

            scene_file >> vertex_1.x >> vertex_1.y >> vertex_1.z;
            scene_file >> vertex_2.x >> vertex_2.y >> vertex_2.z;
            scene_file >> vertex_3.x >> vertex_3.y >> vertex_3.z;
            scene_file >> colour.x >> colour.y >> colour.z;
            scene_file >> emission.x >> emission.y >> emission.z;

            auto triangle = std::make_unique<Triangle>(vertex_1, vertex_2, vertex_3);
            auto material = std::make_unique<Diffuse_material>(colour, emission);
            triangle->set_material(std::move(material));
            scene.add_shape(std::move(triangle));
        } else if (keyword == "BOX") {
            Vec3 min, max;
            Vec3 rotation;
            Vec3 colour;
            Vec3 emission;

            scene_file >> min.x >> min.y >> min.z;
            scene_file >> max.x >> max.y >> max.z;
            scene_file >> rotation.x >> rotation.y >> rotation.z;
            scene_file >> colour.x >> colour.y >> colour.z;
            scene_file >> emission.x >> emission.y >> emission.z;

            auto box = std::make_unique<Box>(min, max, rotation);
            auto material = std::make_unique<Diffuse_material>(colour, emission);
            box->set_material(std::move(material));
            scene.add_shape(std::move(box));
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
              << "\tNumber of shapes:          " << scene.m_shapes.size() << std::endl
              << "\tPreview buffer file:       " << renderer_settings.preview_filename << std::endl;

    scene.m_use_acceleration_structure = use_bvh;
    if (use_bvh) {
        std::cout << "[PARSE SCENE] Building BVH" << std::endl;
        scene.build();
    }

    // tmp
    scene.m_bvh.save_to_disk("bvh.txt");

    Camera camera(camera_position, image_width, image_height, fov, aperture_radius);
    Renderer renderer(scene, camera, renderer_settings);

    renderer.render_slow(output_filename.c_str(), true);
}


int main(int argc, char* argv[]) {
    if (argc == 3) {
        parse_scene_and_render(argv[1], argv[2]);
    } else {
        std::cout << "Usage abc [scene_filename] [preview_filename]" << std::endl;
    }

    return EXIT_SUCCESS;
}