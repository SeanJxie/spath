#include "shape.hh"

Aabb Sphere::get_local_bounding_box() const {
    Vec3 corner = Vec3{1.0, 1.0, 1.0};
    return Aabb{corner * -1.0, corner};
}

bool Sphere::local_intersect(const Ray& ray, ShapeIntersection& intersection) const {
    // We're in local space here with sphere x^2+y^2+z^2=1
    double a = ray.direction.length_squared();
    double b = 2.0 * ray.origin.dot(ray.direction);
    double c = ray.origin.length_squared() - 1.0;
    double d = b * b - 4.0 * a * c;

    if (d < 0.0) {
        return false;
    }

    double sqrt_d = std::sqrt(d);
    double a_inv = 1.0 / a;
    double root = 0.5 * (-b - sqrt_d) * a_inv;

    if (root < INTERSECT_MIN_T || INTERSECT_MAX_T < root) {
        root = 0.5 * (-b + sqrt_d) * a_inv;
        if (root < INTERSECT_MIN_T || INTERSECT_MAX_T < root) {
            return false;
        }
    }

    intersection.t = root;
    intersection.position = ray.at(root);
    intersection.material = m_material.get();
    intersection.normal = intersection.position;

    return true;
}

Aabb Triangle::get_local_bounding_box() const {
    Vec3 min = Vec3{0.0, 0.0, -EPSILON}; // Give some thickness to the z-axis
    Vec3 max = Vec3{1.0, 1.0, EPSILON};

    return Aabb{min, max};
}

bool Triangle::local_intersect(const Ray& ray, ShapeIntersection& intersection) const {
    // In general for vertices A, B, C, a point P on the triangle has Barycentric form 
    //     P = (A(1-u-v) + Bu + Cv)
    // But we're in local coordinates (CCW) with A=(0,0,0), B=(0,1,0), C=(1,0,0), so
    // it collapses nicely to 
    //     P = (0,1,0)u + (1,0,0)v = (v,u,0).
    //
    // Since conditions to stay in the triangle are u,v > 0 with u + v <= 1, all we need to do 
    // is check where the ray hits the z-plane, and check those conditions.
    //
    // Then, r(t)=O + Dt=(v,u,0) is our system. Explicitly,
    //
    //     O.x + D.x * t = v   (1)
    //     O.y + D.y * t = u   (2)
    //     O.z + D.z * t = 0   (3)
    //
    // From (3), we get t = - O.z / D.z. Then (1) and (2) are immediately solved.

    // Parallel rays travelling in the z-plane
    if (std::abs(ray.direction.z) < EPSILON) {
        return false;
    }

    double t = -ray.origin.z / ray.direction.z;

    // Outisde of range, don't need to proceed
    if (t <= INTERSECT_MIN_T || t >= INTERSECT_MAX_T) {
        return false;
    }

    double u = ray.origin.y + ray.direction.y * t;
    double v = ray.origin.x + ray.direction.x * t;
    Vec3 normal = Vec3{0.0, 0.0, -1.0};

    // Backface cull
    if (normal.dot(ray.direction) > 0.0) {
        return false;
    }

    // Check u, v conditions

    if (u < -EPSILON || u - 1.0 > EPSILON) { 
        return false;
    }

    if (v < -EPSILON || u + v - 1.0 > EPSILON) {
        return false;
    }

    intersection.t = t;
    intersection.position = ray.at(t);
    intersection.normal = normal;
    intersection.material = m_material.get();

    return true;
}