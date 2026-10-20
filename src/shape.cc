#include "shape.hh"

Aabb Sphere::get_bounding_box_local() const {
    Vec3 corner = Vec3{1.0, 1.0, 1.0};
    return Aabb{corner * -1.0, corner};
}

bool Sphere::intersect_t_local(const Ray& r, double& t) const {
    // We're in local space here with sphere x^2+y^2+z^2=1
    double a = r.direction.length_squared();
    double b = 2.0 * r.origin.dot(r.direction);
    double c = r.origin.length_squared() - 1.0;
    double d = b * b - 4.0 * a * c;

    if (d < 0.0) {
        return false;
    }

    double sqrt_d = std::sqrt(d);
    double a_inv = 1.0 / a;
    double root = 0.5 * (-b - sqrt_d) * a_inv;

    if (INVALID_T(root)) {
        root = 0.5 * (-b + sqrt_d) * a_inv;
        if (INVALID_T(root)) {
            return false;
        }
    }

    t = root;

    return true;
}

bool Sphere::intersect_local(const Ray& r, Shape_intersection& intersection) const {
    double root;

    if (intersect_t_local(r, root)) {
        intersection.t = root;
        intersection.point = r.at(root);
        intersection.normal = intersection.point;
        intersection.set_shape(this);
        return true;
    } 

    return false;
}

Surface_sample Sphere::sample_surface_local(const Vec2& sample) const {
    Vec3 p = map_to_unit_sphere(sample);
    return Surface_sample{
        p,
        p,
        1.0 / m_surface_area
    };
}

Solid_angle_sample Sphere::sample_solid_angle_world(const Vec3& x, const Vec2& sample) const {
    Solid_angle_sample out;

    // Only works for perfect spheres and not ellipsoids
    Vec3 to_center = m_center - x;
    double dist_sqr = to_center.length_squared();
    double radius_sqr = m_radius * m_radius;

    Vec3 axis = to_center.normalized();

    // Max angle subtended by sphere when viewed from x
    double cos_max = std::sqrt(1.0 - radius_sqr / dist_sqr);

    // Uniform sample over solid angle
    double cos_theta = 1.0 - sample.x * (1.0 - cos_max);
    double sin_theta = std::sqrt(std::abs(1.0 - cos_theta * cos_theta));
    double phi = 2.0 * PI * sample.y;

    Vec3 local_direction = Vec3{sin_theta * std::cos(phi), sin_theta * std::sin(phi), cos_theta};

    out.direction = Orthnormal_basis(axis).to_world(local_direction);
    out.pdf = 1.0 / (2.0 * PI * (1.0 - cos_max));
    
    double projection = to_center.dot(out.direction);
    double half_chord = std::sqrt(std::max(0.0, projection * projection - (dist_sqr - radius_sqr)));

    out.dist = projection - half_chord;

    return out;
}

double Sphere::pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const {
    // Repeat the PDF computation from sample_solid_angle_world
    Vec3 to_center = m_local_to_world.offset - x;
    double dist_sqr = to_center.length_squared();
    double radius_sqr = m_local_to_world.linear.x11 * m_local_to_world.linear.x11;
    double cos_max = std::sqrt(1.0 - radius_sqr / dist_sqr);

    Vec3 axis = to_center.normalized();

    // Check whether the direction lies inside the cone
    if (direction.normalized().dot(axis) < cos_max) {
        return 0.0;
    }

    return 1.0 / (2.0 * PI * (1.0 - cos_max));
}

Aabb Triangle::get_bounding_box_local() const {
    Vec3 min = Vec3{0.0, 0.0, -EPSILON}; // Give some thickness to the z-axis
    Vec3 max = Vec3{1.0, 1.0, EPSILON};

    return Aabb{min, max};
}

bool Triangle::intersect_t_local(const Ray& r, double& t) const {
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
    if (std::abs(r.direction.z) < EPSILON) {
        return false;
    }

    t = -r.origin.z / r.direction.z;

    // Outisde of range, don't need to proceed
    if (INVALID_T(t)) {
        return false;
    }

    double u = r.origin.y + r.direction.y * t;
    double v = r.origin.x + r.direction.x * t;

    // Backface cull
    if (Vec3{0.0, 0.0, -1.0}.dot(r.direction) > 0.0) {
        return false;
    }

    // Check u, v conditions

    if (u < -EPSILON || u - 1.0 > EPSILON) { 
        return false;
    }

    if (v < -EPSILON || u + v - 1.0 > EPSILON) {
        return false;
    }

    return true;
}

bool Triangle::intersect_local(const Ray& r, Shape_intersection& intersection) const {
    double t;

    if (intersect_t_local(r, t)) {
        intersection.t = t;
        intersection.point = r.at(t);
        intersection.normal = Vec3{0.0, 0.0, -1.0};
        intersection.set_shape(this);
        return true;
    }

    return false;
}

Surface_sample Triangle::sample_surface_local(const Vec2& sample) const {
    Vec2 sample_xy = map_to_unit_triangle(sample);
    return Surface_sample{
        Vec3{sample_xy.x, sample_xy.y, 0.0},
        Vec3{0.0, 0.0, -1.0},
        1.0 / m_surface_area
    };
}

Solid_angle_sample Triangle::sample_solid_angle_world(const Vec3& x, const Vec2& sample) const {
    Solid_angle_sample out;

    Surface_sample y = sample_surface(sample);

    Vec3 displacement = y.point - x;
    double dist_sqr = displacement.length_squared();

    if (dist_sqr <= EPSILON * EPSILON) {
        return out;
    }

    double dist = std::sqrt(dist_sqr);
    Vec3 wi = displacement * (1.0 / dist);

    double cos_theta_y = std::abs(
        y.normal.dot(wi.neg())
    );

    if (cos_theta_y <= EPSILON) {
        return out;
    }

    out.direction = wi;
    out.dist = dist;

    // Convert area PDF to solid angle PDF
    out.pdf = y.pdf * dist_sqr / cos_theta_y;

    return out;
}

double Triangle::pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const {
    Ray ray{x, direction.normalized()};

    Shape_intersection hit;

    if (!intersect(ray, hit)) {
        return 0.0;
    }

    double dist_sqr = (hit.point - x).length_squared();

    if (dist_sqr <= EPSILON * EPSILON) {
        return 0.0;
    }

    double cos_theta_y = std::abs(
        hit.normal.dot(ray.direction.neg())
    );

    if (cos_theta_y <= EPSILON) {
        return 0.0;
    }

    double pdf_area = 1.0 / m_surface_area;

    return pdf_area * dist_sqr / cos_theta_y;
}

Aabb Box::get_bounding_box_local() const {
    return Aabb{Vec3{0.0, 0.0, 0.0}, Vec3{1.0, 1.0, 1.0}};
}

bool Box::intersect_t_local(const Ray& r, double &t) const {
    // For this, we just copy intersect_local, since the return logic
    // gets a little messy
    
    double q, r_;    
    double closest_t = INTERSECT_MAX_T;
    bool hit = false;

    for (int axis = 0; axis < 3; ++axis) {
        // Check that ray is not parallel to the axis-plane
        double              direction_axis_component = r.direction.x;
        if      (axis == 1) direction_axis_component = r.direction.y;
        else if (axis == 2) direction_axis_component = r.direction.z;
        
        if (std::abs(direction_axis_component) < EPSILON) {
            continue;
        }

        // Compute t for the axis = 0 face
        double              origin_axis_component = r.origin.x;
        if      (axis == 1) origin_axis_component = r.origin.y;
        else if (axis == 2) origin_axis_component = r.origin.z;
        
        // Compute intersection for both faces of the axis
        for (int face = 0; face < 2; ++face) {
            t = (static_cast<double>(face) - origin_axis_component) / direction_axis_component;
            if (INVALID_T(t) || t >= closest_t) {
                continue;
            }

            // Technically we can compute q first, check it,
            // then compute r, to save some potentially redundant operations.
            q = r.origin.y + r.direction.y * t;
            r_ = r.origin.z + r.direction.z * t;
            if (axis == 1) {
                q = r.origin.x + r.direction.x * t;
                r_ = r.origin.z + r.direction.z * t;
            } else if (axis == 2) {
                q = r.origin.x + r.direction.x * t;
                r_ = r.origin.y + r.direction.y * t;
            }
            // Check if 0 < p, q < 1 (with small leeway for imprecision)
            if (q < -EPSILON || q - 1.0 > EPSILON || r_ < -EPSILON || r_ - 1.0 > EPSILON ) {
                continue;
            }

            closest_t = t;
            hit = true;
        }
    }

    if (hit) {
        t = closest_t;
    }
    return hit;
}

bool Box::intersect_local(const Ray& ray, Shape_intersection& intersection) const {
    // How can a ray enter a unit box?
    // Well just check if it hits the 6 planes, x/y/z=0, x/y/z=1 
    // and check that the hit is in [0, 1] for each axis
    //
    // A ray is r(t) = O + Dt. 

    // Check if t can be computed.
    //
    // For the x = 0 face, t = -origin.x / direction.x
    // for the x = 1 face, t = (1 - origin.x) / direction.x
    //
    // Then, q, r can be solved by plugging in t to the two other axis components.
    // The same goes for the y and z axes

    double t, q, r;    
    double closest_t = INTERSECT_MAX_T;
    bool hit = false;

    for (int axis = 0; axis < 3; ++axis) {
        // Check that ray is not parallel to the axis-plane
        double              direction_axis_component = ray.direction.x;
        if      (axis == 1) direction_axis_component = ray.direction.y;
        else if (axis == 2) direction_axis_component = ray.direction.z;
        
        if (std::abs(direction_axis_component) < EPSILON) {
            continue;
        }

        // Compute t for the axis = 0 face
        double              origin_axis_component = ray.origin.x;
        if      (axis == 1) origin_axis_component = ray.origin.y;
        else if (axis == 2) origin_axis_component = ray.origin.z;
        
        // Compute intersection for both faces of the axis
        for (int face = 0; face < 2; ++face) {
            t = (static_cast<double>(face) - origin_axis_component) / direction_axis_component;
            if (INVALID_T(t) || t >= closest_t) {
                continue;
            }

            // Technically we can compute q first, check it,
            // then compute r, to save some potentially redundant operations.
            q = ray.origin.y + ray.direction.y * t;
            r = ray.origin.z + ray.direction.z * t;
            if (axis == 1) {
                q = ray.origin.x + ray.direction.x * t;
                r = ray.origin.z + ray.direction.z * t;
            } else if (axis == 2) {
                q = ray.origin.x + ray.direction.x * t;
                r = ray.origin.y + ray.direction.y * t;
            }
            // Check if 0 < p, q < 1 (with small leeway for imprecision)
            if (q < -EPSILON || q - 1.0 > EPSILON || r < -EPSILON || r - 1.0 > EPSILON ) {
                continue;
            }

            closest_t = t;
            intersection.t = t;
            intersection.point = ray.at(t);
            intersection.set_shape(this);

            double normal_direction = (face == 0) ? -1.0 : 1.0;
            intersection.normal = Vec3{normal_direction, 0.0, 0.0};
            if      (axis == 1) intersection.normal = Vec3{0.0, normal_direction, 0.0};
            else if (axis == 2) intersection.normal = Vec3{0.0, 0.0, normal_direction};

            hit = true;
        }
    }

    return hit;
}

Surface_sample Box::sample_surface_local(const Vec2& sample) const {
    Vec3 p = map_to_unit_cube(sample);

    int face = static_cast<int>(6.0 * sample.x);

    static const Vec3 face_normals[6] = {
        { 1.0,  0.0,  0.0}, // x = 1
        {-1.0,  0.0,  0.0}, // x = 0
        { 0.0,  1.0,  0.0}, // y = 1
        { 0.0, -1.0,  0.0}, // y = 0
        { 0.0,  0.0,  1.0}, // z = 1
        { 0.0,  0.0, -1.0}  // z = 0
    };

    Vec3 normal = face_normals[face];

    double face_area;
    if (face < 2) {
        face_area = m_dimensions.y * m_dimensions.z; // +-x
    } else if (face < 4) {
        face_area = m_dimensions.x * m_dimensions.z; // +-y
    } else {
        face_area = m_dimensions.x * m_dimensions.y; // +-z
    }

    return Surface_sample{
        p,
        normal,
        1.0 / (6.0 * face_area)
    };
}

Solid_angle_sample Box::sample_solid_angle_world(const Vec3& x, const Vec2& sample) const {
    std::cout << "Box::sample_solid_angle_world is not implemented" << std::endl;
    return Solid_angle_sample{};
}

double Box::pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const {
    std::cout << "Box::pdf_solid_angle_world is not implemented" << std::endl;
    return 0.0;
}