#ifndef INTEGRATOR_HH
#define INTEGRATOR_HH

#include "vector.hh"
#include "ray.hh"
#include "scene.hh"
#include "sample.hh"
#include "bsdf.hh"

struct Path_integrator {
    Path_integrator(int max_bounces, bool use_nee) : m_max_bounces(max_bounces), m_use_nee(use_nee) {};

    // When we ask for "L_i(ray)" (incident/incoming radiance), we mean
    //
    // "How much radiance arrives at the origin of this ray coming from the direction in which the ray points?"
    // 
    // Can get a little confusing in development when we work with directions

    // Radiance in our case will be compressed into 3 channels R, G, B.
    // Could be fun to move to sampled spectrum instead of RGB. Intuitively, seems simple enough.
    Vec3 li_recursive(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const;
    Vec3 li_iterative(const Ray& ray, const Scene& scene, Sampler& sampler) const;

    int m_max_bounces;
    bool m_use_nee = true;
};

#endif /* INTEGRATOR_HH */