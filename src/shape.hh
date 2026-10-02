#ifndef SHAPE_HH
#define SHAPE_HH

#include "vector.hh"
#include "ray.hh"
#include "aabb.hh"
#include "material.hh"

const double INTERSECT_MIN_T = EPSILON;
const double INTERSECT_MAX_T = 1e4;

struct ShapeIntersection;

struct Shape {
    virtual Aabb get_bounding_box() const = 0;
    virtual bool intersect(const Ray& r, ShapeIntersection& intersection) const = 0;
    virtual const Material& get_material() const = 0;
    virtual ~Shape() = default;
};

struct ShapeIntersection {
    double t = INTERSECT_MAX_T;
    Vec3 position;
    Vec3 normal;
    bool normal_facing_out;
    const Material* material;

    void set_normal_orientation(const Vec3& ray_direction, const Vec3& normal) {
        // Just check if the dot product of the ray is positive, which means the angle
        // between the two vectors is acute
        normal_facing_out = normal.dot(ray_direction) > 0;
    }

    // Uses the info it alread has to generate a bsdf sample
    Bsdf_sample sample(const Vec3& outgoing_direction, const Vec2& sample) const {
        return material->sample(outgoing_direction, *this, sample);
    };
};

struct Sphere : public Shape {
    Sphere(const Vec3& position, double radius, const Material& material) 
        : m_position(position), m_radius(radius), m_material(&material) {};

    Aabb get_bounding_box() const;
    bool intersect(const Ray& r, ShapeIntersection& intersection) const;
    const Material& get_material() const;

    Vec3 m_position;
    double m_radius;
    const Material* m_material;
};


#endif /* SHAPE_HH */