#ifndef INTEGRATOR_HH
#define INTEGRATOR_HH

#include "vector.hh"
#include "ray.hh"
#include "scene.hh"
#include "sample.hh"
#include "bsdf.hh"

struct Path_integrator {
    Path_integrator(int max_bounces) : m_max_bounces(max_bounces) {};

    // Radiance in our case will be compressed into 3 channels R, G, B.
    // Could be fun to move to sampled spectrum instead of RGB. Intuitively, seems simple enough.
    Vec3 incoming_radiance(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const;

    int m_max_bounces;
    bool m_use_next_event_estimation = true;
};

#endif /* INTEGRATOR_HH */