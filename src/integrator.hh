#ifndef INTEGRATOR_HH
#define INTEGRATOR_HH

#include "vector.hh"
#include "ray.hh"
#include "scene.hh"
#include "sample.hh"
#include "bsdf.hh"

struct Renderer_profile;

struct Path_integrator {
    Path_integrator(int max_bounces, bool use_nee, bool use_basic_environment_light) 
        : m_max_bounces(max_bounces), m_use_nee(use_nee), m_use_basic_environment_light(use_basic_environment_light) {};

    // When we ask for "L_i(ray)" (incident/incoming radiance), we mean what is the radiance travelling
    // towards the origin of the ray from the direction the ray's pointing?
    //
    // Radiance in our case will be represented by 3 channels R, G, B.
    // Could be interesting to move to a sampled spectrum of visible light instead of just RGB. 
    // Intuitively, SEEMS simple enough.

    Vec3 li_recursive(const Ray& ray, const Scene& scene, Sampler& sampler, int depth) const; // DEPRECATED
    Vec3 li_iterative(const Ray& ray, const Scene& scene, Sampler& sampler, Renderer_profile& profile) const;

    static double power_heuristic(double pdf_1, double pdf_2) {
        double pdf_1_sqr = pdf_1 * pdf_1;
        double pdf_2_sqr = pdf_2 * pdf_2;

        if (pdf_1_sqr + pdf_2_sqr == 0.0) {
            return 0.0;
        }

        return (pdf_1_sqr) / (pdf_1_sqr + pdf_2_sqr);
    };

    int m_max_bounces;
    bool m_use_nee = true;
    bool m_use_basic_environment_light = false;
};

#endif /* INTEGRATOR_HH */