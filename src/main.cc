#include <iostream>
#include <random>
#include <fstream>
#include <chrono>

#include "image.hh"
#include "camera.hh"
#include "renderer.hh"
#include "bvh.hh"

void test_image() {
    Image im(1000, 1000);

    im.write_pixel(0, 0, 255, 0, 255);
    im.write_pixel(99, 99, 255, 0, 255);
    im.write_pixel(0, 99, 255, 0, 255);
    im.write_pixel(99, 0, 255, 0, 255);

    int i, j;
    double width = static_cast<double>(im.m_width);
    double height = static_cast<double>(im.m_height);
    for (i = 0; i < height; ++i) {
        for (j = 0; j < width; ++j) {
            double inorm = i / height - 0.5;
            double jnorm = j / width - 0.5;
            if (inorm * inorm + jnorm * jnorm <= 0.25 * 0.25) {
                im.write_pixel(i, j, 255, 255, 255);
            }
        }
    }

    im.save_image_png("test.png");
}

void test_intersection() {
    int width = 1280;
    int height = 720;

    std::mt19937 gen(1234);
    std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
    std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
    std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
    std::uniform_int_distribution<int> c_distrib(0, 255);

    std::ofstream times_output("./times_only_acc.txt");
    const int N_TESTS = 1000;

    for (int k = 0; k < N_TESTS; ++k) {
        std::cout << "TESTING FOR " << k + 1 << " SPHERES" << std::endl;

        // Generate random shapes
        Scene scene;

        for (int i = 0; i < k + 1; ++i) {
            scene.add_shape(
                std::make_unique<Sphere>(
                    Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)}, 
                    r_distrib(gen),
                    Vec3{static_cast<double>(c_distrib(gen)), static_cast<double>(c_distrib(gen)), static_cast<double>(c_distrib(gen))}
                )
            );
        }
        
        Camera cam(Vec3{0, 0, 0}, width, height, 0, 0);

        Renderer rend(scene, cam);
        
        // scene.m_use_acceleration_structure = false;

        // auto start = std::chrono::steady_clock::now();
        // rend.render_slow("");
        // auto end = std::chrono::steady_clock::now();

        // auto elapsed_no_bvh = end - start;
        // std::chrono::duration<double> sec_no_acc = elapsed_no_bvh; 
        
        // rend.m_image_buffer.clear();

        scene.m_use_acceleration_structure = true;

        scene.build();

        auto start = std::chrono::steady_clock::now();
        rend.render_slow("");
        auto end = std::chrono::steady_clock::now();

        auto elapsed_bvh = end - start;
        std::chrono::duration<double> sec_acc = elapsed_bvh; 
        
        times_output << sec_acc.count() << std::endl;
        //times_output << sec_no_acc.count() << " " << sec_acc.count()  << std::endl;
    }

    times_output.close();
}

void test_path() {
    int width = 1280;
    int height = 720;

    Scene scene;

    // std::mt19937 gen(1234);
    // std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
    // std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
    // std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
    // std::uniform_int_distribution<int> c_distrib(0, 255);
    // for (int i = 0; i < 100; ++i) {

    //     Vec3 position = Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)};
    //     double radius = r_distrib(gen);
    //     Vec3 colour = Vec3{
    //         static_cast<double>(c_distrib(gen)), 
    //         static_cast<double>(c_distrib(gen)), 
    //         static_cast<double>(c_distrib(gen))
    //     };

    //     scene.add_shape(std::make_unique<Sphere>(position, radius, colour));
    // }

    scene.add_shape(std::make_unique<Sphere>(Vec3{0.0, 0.0, 5.0}, 1.0, Vec3{0.0, 0.0, 0.0}));
    scene.add_shape(std::make_unique<Sphere>(Vec3{0.0, 501, 5.0}, 500.0, Vec3{0.0, 0.0, 0.0}));

    scene.build();

    Camera cam(Vec3{0, 0, 0}, width, height, 0, 0);
    Renderer rend(scene, cam);

    rend.render_slow("skybox.png");
}

void test_bvh() {
    const int N_SPHERES = 10;

    Scene scene;

    std::ofstream spheres_output("./spheres.txt");

    std::mt19937 gen(1234);
    std::uniform_real_distribution<double> z_distrib(10.0, 100.0);
    std::uniform_real_distribution<double> xy_distrib(-25.0, 25.0);
    std::uniform_real_distribution<double> r_distrib(1.0, 1.0);
    std::uniform_int_distribution<int> c_distrib(0, 255);
    for (int i = 0; i < N_SPHERES; ++i) {

        Vec3 position = Vec3{xy_distrib(gen), xy_distrib(gen), z_distrib(gen)};
        double radius = r_distrib(gen);
        Vec3 colour = Vec3{
            static_cast<double>(c_distrib(gen)), 
            static_cast<double>(c_distrib(gen)), 
            static_cast<double>(c_distrib(gen))
        };

        scene.add_shape(std::make_unique<Sphere>(position, radius, colour));

        std::cout << "Writing sphere " << i << std::endl;
        spheres_output 
            << position
            << " " 
            << radius
            << std::endl;
    }

    spheres_output.close();

    scene.m_bvh.build(scene.m_shapes);

    std::ofstream bboxes_output("./bboxes.txt");

    for (int i = 0; i < scene.m_bvh.m_node_lookup.size(); ++i) {
        std::cout << "Writing bounding box " << i << std::endl;
        bboxes_output 
            << scene.m_bvh.m_node_lookup[i].bounding_box.min 
            << " " 
            << scene.m_bvh.m_node_lookup[i].bounding_box.max 
            << " "
            << scene.m_bvh.m_node_lookup[i].depth
            << std::endl;
    }

    bboxes_output.close();
}

int main() {
    test_path();

    return EXIT_SUCCESS;
}