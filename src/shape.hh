#ifndef SHAPE_HH
#define SHAPE_HH

#include "vector.hh"
#include "ray.hh"
#include "aabb.hh"

const double INTERSECT_MIN_T = 1e-5;
const double INTERSECT_MAX_T = 1e4;

struct ShapeIntersection;

struct Shape {
    virtual Aabb get_bounding_box() const = 0;
    virtual bool intersect(const Ray& r, ShapeIntersection& intersection) const = 0;
    virtual Vec3 get_colour() const = 0;
};

struct ShapeIntersection {
    Ray ray;
    double t = INTERSECT_MAX_T;
    Vec3 position;
    Vec3 normal;
    const Shape* shape;
};

struct Sphere : public Shape {
    Sphere(const Vec3& position, double radius, const Vec3& colour) 
        : m_position(position), m_radius(radius), m_colour(colour) {};

    Aabb get_bounding_box() const;
    bool intersect(const Ray& r, ShapeIntersection& intersection) const;
    Vec3 get_colour() const;

    Vec3 m_position;
    double m_radius;
    Vec3 m_colour;
};


#endif /* SHAPE_HH */