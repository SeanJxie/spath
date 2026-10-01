#include "shape.hh"

Aabb Sphere::get_bounding_box() const {
    Vec3 corner = Vec3{m_radius, m_radius, m_radius};
    return Aabb{m_position - corner, m_position + corner};
}

bool Sphere::intersect(const Ray& ray, ShapeIntersection& intersection) const {
    Vec3 offset = ray.origin - m_position;
    double a = ray.direction.length_sqaured();
    double b_half = offset.dot(ray.direction);
    double c = offset.length_sqaured() - m_radius * m_radius;
    double d = b_half * b_half - a * c;

    if (d < 0.0) {
        return false;
    }

    double sqrt_d = std::sqrt(d);
    double a_inv = 1.0 / a;
    double root = (-b_half - sqrt_d) * a_inv;

    if (root < INTERSECT_MIN_T || INTERSECT_MAX_T < root) {
        root = (-b_half + sqrt_d) * a_inv;
        if (root < INTERSECT_MIN_T || INTERSECT_MAX_T < root) {
            return false;
        }
    }

    intersection.t = root;
    intersection.position = ray.at(root);
    intersection.material = &m_material;
    intersection.normal = (intersection.position - m_position) * (1.0 / m_radius);

    return true;
}

const Material& Sphere::get_material() const {
    return m_material;
}