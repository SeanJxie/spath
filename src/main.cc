#include <iostream>
#include <random>
#include <fstream>
#include <chrono>

#include "image.hh"
#include "camera.hh"
#include "renderer.hh"
#include "bvh.hh"
#include "sample.hh"


// void test_intersection() {
//     int width = 1280;
//     int height = 720;

//     std::mt19937 gen(1234);
//     std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
//     std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
//     std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
//     std::uniform_int_distribution<int> c_distrib(0, 255);

//     std::ofstream times_output("./times_only_acc.txt");
//     const int N_TESTS = 1000;

//     for (int k = 0; k < N_TESTS; ++k) {
//         std::cout << "TESTING FOR " << k + 1 << " SPHERES" << std::endl;

//         // Generate random shapes
//         Scene scene;

//         for (int i = 0; i < k + 1; ++i) {
//             scene.add_shape(
//                 std::make_unique<Sphere>(
//                     Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)}, 
//                     r_distrib(gen),
//                     Vec3{static_cast<double>(c_distrib(gen)), static_cast<double>(c_distrib(gen)), static_cast<double>(c_distrib(gen))}
//                 )
//             );
//         }
        
//         Camera cam(Vec3{0, 0, 0}, width, height, 0, 0);

//         Renderer rend(scene, cam, Renderer_settings{1, 10});
        
//         // scene.m_use_acceleration_structure = false;

//         // auto start = std::chrono::steady_clock::now();
//         // rend.render_slow("");
//         // auto end = std::chrono::steady_clock::now();

//         // auto elapsed_no_bvh = end - start;
//         // std::chrono::duration<double> sec_no_acc = elapsed_no_bvh; 
        
//         // rend.m_image_buffer.clear();

//         scene.m_use_acceleration_structure = true;

//         scene.build();

//         auto start = std::chrono::steady_clock::now();
//         rend.render_slow("", false);
//         auto end = std::chrono::steady_clock::now();

//         auto elapsed_bvh = end - start;
//         std::chrono::duration<double> sec_acc = elapsed_bvh; 
        
//         times_output << sec_acc.count() << std::endl;
//         //times_output << sec_no_acc.count() << " " << sec_acc.count()  << std::endl;
//     }

//     times_output.close();
// }

// void test_path() {
//     int width = 1280;
//     int height = 720;

//     Scene scene;

//     // std::mt19937 gen(1234);
//     // std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
//     // std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
//     // std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
//     // std::uniform_int_distribution<int> c_distrib(0, 255);
//     // for (int i = 0; i < 100; ++i) {

//     //     Vec3 position = Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)};
//     //     double radius = r_distrib(gen);
//     //     Vec3 colour = Vec3{
//     //         static_cast<double>(c_distrib(gen)), 
//     //         static_cast<double>(c_distrib(gen)), 
//     //         static_cast<double>(c_distrib(gen))
//     //     };

//     //     scene.add_shape(std::make_unique<Sphere>(position, radius, colour));
//     // }

//     scene.add_shape(std::make_unique<Sphere>(Vec3{0.0, 0.0, 5.0}, 1.0, Vec3{0.0, 0.0, 0.0}));
//     scene.add_shape(std::make_unique<Sphere>(Vec3{0.0, 501, 5.0}, 500.0, Vec3{0.0, 0.0, 0.0}));

//     scene.build();

//     Camera cam(Vec3{0, 0, 0}, width, height, 0, 0);
//     Renderer rend(scene, cam, Renderer_settings{1, 10});

//     rend.render_slow("skybox.png", false);
// }

// void test_bvh() {
//     const int N_SPHERES = 10;

//     Scene scene;

//     std::ofstream spheres_output("./spheres.txt");

//     std::mt19937 gen(1234);
//     std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
//     std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
//     std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
//     std::uniform_int_distribution<int> c_distrib(0, 255);
//     for (int i = 0; i < N_SPHERES; ++i) {

//         Vec3 position = Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)};
//         double radius = r_distrib(gen);
//         Vec3 colour = Vec3{
//             static_cast<double>(c_distrib(gen)), 
//             static_cast<double>(c_distrib(gen)), 
//             static_cast<double>(c_distrib(gen))
//         };

//         scene.add_shape(std::make_unique<Sphere>(position, radius, colour));

//         std::cout << "Writing sphere " << i << std::endl;
//         spheres_output 
//             << position
//             << " " 
//             << radius
//             << std::endl;
//     }

//     spheres_output.close();

//     scene.m_bvh.build(scene.m_shapes);

//     std::ofstream bboxes_output("./bboxes.txt");

//     for (int i = 0; i < scene.m_bvh.m_node_lookup.size(); ++i) {
//         std::cout << "Writing bounding box " << i << std::endl;
//         bboxes_output 
//             << scene.m_bvh.m_node_lookup[i].bounding_box.min 
//             << " " 
//             << scene.m_bvh.m_node_lookup[i].bounding_box.max 
//             << " "
//             << scene.m_bvh.m_node_lookup[i].depth
//             << std::endl;
//     }

//     bboxes_output.close();
// }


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