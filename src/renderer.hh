#ifndef RENDERER_HH
#define RENDERER_HH

#include <memory>

#include "image.hh"
#include "camera.hh"
#include "shape.hh"
#include "scene.hh"
#include "integrator.hh"
#include "sample.hh"

struct Renderer {
    Renderer(const Scene& scene, Camera& camera) 
        : m_scene(scene),
          m_camera(camera), 
          m_image_buffer(Image(camera.m_width, camera.m_height)) 
    {};

    void render_slow(const char* filename);

    const Scene& m_scene;
    const Camera& m_camera;

    Image m_image_buffer;

    int m_samples_per_pixel = 4;
};


#endif /* RENDERER_HH */