#include <iostream>
#include <random>
#include <fstream>
#include <chrono>

#include "image.hh"
#include "camera.hh"
#include "renderer.hh"
#include "bvh.hh"
#include "sample.hh"

void parse_scene_and_render(const char* scene_filename) {

    // Store settings
    int image_width, image_height;

    Renderer_settings renderer_settings;
    
    Vec3 camera_position;
    double fov;
    double aperture_radius;

    bool use_bvh;

    std::string output_filename;

    Scene scene;

    std::ifstream scene_file(scene_filename);
    std::string keyword;

    std::vector<std::unique_ptr<Material>> materials;

    Uniform_sampler sampler(6767);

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
            materials.push_back(std::make_unique<Diffuse_material>(colour, emission));
            scene.add_shape(std::make_unique<Sphere>(position, radius, *materials.back()));
        } else if (keyword == "OUTPUT_FILE") {
            scene_file >> output_filename;
        } else {
            std::cout << "Unrecognized keyword: " << keyword << std::endl;
        }
    }

    scene.m_use_acceleration_structure = use_bvh;
    if (use_bvh) {
        scene.build();
    }

    // tmp
    scene.m_bvh.save_to_disk("bvh.txt");

    Camera camera(camera_position, image_width, image_height, fov, aperture_radius);
    Renderer renderer(scene, camera, renderer_settings);

    renderer.render_slow(output_filename.c_str(), true);
}


int main(int argc, char* argv[]) {
    
    if (argc == 2) {
        parse_scene_and_render(argv[1]);
    }

    return EXIT_SUCCESS;
}