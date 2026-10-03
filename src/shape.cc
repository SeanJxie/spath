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
    intersection.material = m_material.get();
    intersection.normal = (intersection.position - m_position) * (1.0 / m_radius);

    return true;
}

void Sphere::set_material(std::unique_ptr<Material> material) {
    m_material = std::move(material);
}

const Material* Sphere::get_material() const {
    return m_material.get();
}

Aabb Triangle::get_bounding_box() const {
    Vec3 min = Vec3{
        std::min({m_vertex_1.x, m_vertex_2.x, m_vertex_3.x}),
        std::min({m_vertex_1.y, m_vertex_2.y, m_vertex_3.y}),
        std::min({m_vertex_1.z, m_vertex_2.z, m_vertex_3.z})
    };
    
    Vec3 max = Vec3{
        std::max({m_vertex_1.x, m_vertex_2.x, m_vertex_3.x}),
        std::max({m_vertex_1.y, m_vertex_2.y, m_vertex_3.y}),
        std::max({m_vertex_1.z, m_vertex_2.z, m_vertex_3.z})
    };

    // If the triangle's (near) coplanar with x, y, or z planes,
    // the bounding box could be very thin, which 
    // isn't too comfy to work with numerically, so we thicken it up a bit
    //
    // Should probably have this as an Aabb method like thicken() or something

    Vec3 spans = max - min;

    if (std::abs(spans.x) < EPSILON) {
        min.x -= 0.05;
        max.x += 0.05;
    }

    if (std::abs(spans.y) < EPSILON) {
        min.y -= 0.05;
        max.y += 0.05;
    }

    if (std::abs(spans.z) < EPSILON) {
        min.z -= 0.05;
        max.z += 0.05;
    }

    return Aabb{min, max};
}

bool Triangle::intersect(const Ray& ray, ShapeIntersection& intersection) const {
    // Implement Moller-Trumbore

    Vec3 edge_1 = m_vertex_2 - m_vertex_1;
    Vec3 edge_2 = m_vertex_3 - m_vertex_1;

    // If ray hits from "behind" the front face of the triangle, register as a no-hit
    // essentially this is backface culling
    Vec3 normal = ray.direction.cross(edge_2); // assumes CCW
    if (normal.dot(ray.direction) > 0) {
        return false;
    }

    Vec3 direction_cross_edge_2 = ray.direction.cross(edge_2);
    double determinant = edge_1.dot(direction_cross_edge_2);

    // If ray is parallel or near-parallel to triangle, register as no-hit
    if (std::abs(determinant) < EPSILON) {
        return false;
    }

    // Barycentric coordinates needs to satisfy u, v > 0 and u + v <= 1
    // for the parametrization to "stay" on or with the triangle boundaries
    // Now we compute u, v and check those conditions. Instead of zero, we 
    // use EPSILON to account for any minor numerical error

    double inv_determinant = 1.0 / determinant;
    Vec3 vertex_1_to_origin = ray.origin - m_vertex_1;
    double u = inv_determinant * vertex_1_to_origin.dot(direction_cross_edge_2);

    if (u < -EPSILON || u - 1.0 > EPSILON) { 
        return false;
    }

    Vec3 vertex_1_to_origin_cross_edge_1 = vertex_1_to_origin.cross(edge_1);
    double v = inv_determinant * ray.direction.dot(vertex_1_to_origin_cross_edge_1);

    if (v < -EPSILON || u + v - 1.0 > EPSILON) {
        return false;
    }

    // If we've reached here, we have that the ray LINE intersects the triangle
    // Now we compute the ray parameter t, to check for out of bounds
    double t = inv_determinant * edge_2.dot(vertex_1_to_origin_cross_edge_1);

    if (t > INTERSECT_MIN_T && t < INTERSECT_MAX_T) {
        intersection.t = t;
        intersection.position = ray.at(t);
        intersection.normal = normal.normalized();
        intersection.set_normal_orientation(ray.direction);
        intersection.material = m_material.get();

        return true;
    }

    return false; // intersection occurs out of bounds
}

void Triangle::set_material(std::unique_ptr<Material> material) {
    m_material = std::move(material);
}

const Material* Triangle::get_material() const {
    return m_material.get();
}