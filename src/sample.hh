#ifndef SAMPLE_HH
#define SAMPLE_HH

#include <random>
#include <cmath>

#include "const.hh"
#include "vector.hh"

struct Sampler {
    virtual double get_1d() = 0;
    virtual Vec2 get_2d() = 0;
};

struct Uniform_sampler : public Sampler {
    Uniform_sampler(int seed) : m_generator(seed), m_distribution(0.0, 1.0) {};

    double get_1d() {
        return static_cast<double>(m_distribution(m_generator));
    }

    Vec2 get_2d() {
        return Vec2{get_1d(), get_1d()};   
    }
    
    std::mt19937 m_generator; // Mersenne Twister PRNG
    std::uniform_real_distribution<double> m_distribution;
};

// 1D and 2D sample distribution mapping utilities
Vec2 map_to_unit_disk(const Vec2& sample);
Vec2 map_to_unit_triangle(const Vec2& sample);
Vec3 map_to_cosine_weighted_unit_hemisphere(const Vec2& sample);
Vec3 map_to_unit_sphere(const Vec2& sample);
Vec3 map_to_unit_cube(const Vec2& sample);

#endif /* SAMPLE_HH */