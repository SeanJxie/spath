#ifndef RENDERER_HH
#define RENDERER_HH

#include <memory>
#include <chrono>
#include <sstream>

#include "image.hh"
#include "camera.hh"
#include "shape.hh"
#include "scene.hh"
#include "integrator.hh"
#include "sample.hh"

struct Renderer_settings {
    int samples_per_pixel;
    int max_bounces;
    double gamma;
    bool use_nee;
    bool use_basic_environment_light;
    const char* snapshot_filename;
};

struct Renderer_snapshot_metadata {
    double time;
    int samples;
};

struct Renderer {
    Renderer(const Scene& scene, Camera& camera, const Renderer_settings& settings) 
        : m_scene(&scene),
          m_camera(&camera), 
          m_settings(&settings),
          m_image_buffer(Image(camera.m_width, camera.m_height)) 
    {};

    void write_snapshot(const Renderer_snapshot_metadata& snapshot, double gamma) const;

    void render_slow(const char* filename, bool write_snapshots);

    void render_flythrough(
        const char* filename,
        std::vector<std::pair<double, Camera_state>> camera_keyframes,
        double framerate, double length, bool write_snapshots, std::string render_mode
    );

    // Quick scene preview render modes useful for debugging/scene set up
    void render_normals(const char* filename, bool write_snapshots);
    void render_shapes(const char* filename, bool write_snapshots);
    void render_primitives(const char* filename, bool write_snapshots);
    

    const Scene* m_scene;
    Camera* m_camera; // would be const*, but render_flythrough modifies the camera according to keyframes

    Image m_image_buffer;

    const Renderer_settings* m_settings;
};


#endif /* RENDERER_HH */