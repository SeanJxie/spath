#ifndef RENDERER_HH
#define RENDERER_HH

#include <memory>
#include <chrono>

#include "image.hh"
#include "camera.hh"
#include "shape.hh"
#include "scene.hh"
#include "integrator.hh"
#include "sample.hh"

struct Renderer_settings {
    int samples_per_pixel;
    int max_bounces;
    bool use_nee;
    bool use_basic_environment_light;
    const char* preview_filename;
};

struct Renderer {
    Renderer(const Scene& scene, Camera& camera, const Renderer_settings& settings) 
        : m_scene(&scene),
          m_camera(&camera), 
          m_settings(&settings),
          m_image_buffer(Image(camera.m_width, camera.m_height)) 
    {};

    void render_slow(const char* filename, bool write_preview);

    // Quick scene preview render modes useful for debugging/scene set up
    void render_normals(const char* filename, bool write_preview);
    void render_shapes(const char* filename, bool write_preview);
    void render_primitives(const char* filename, bool write_preview);

    const Scene* m_scene;
    const Camera* m_camera;

    Image m_image_buffer;

    const Renderer_settings* m_settings;
};


#endif /* RENDERER_HH */