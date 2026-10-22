#ifndef SHAPE_HH
#define SHAPE_HH

#include <algorithm>

#include "vector.hh"
#include "ray.hh"
#include "aabb.hh"
#include "material.hh"
#include "transform.hh"

inline unsigned long global_primitive_count = 0;

#define INVALID_T(t) (t < INTERSECT_MIN_T || t > INTERSECT_MAX_T)

struct Shape; // forward declare for Shape_intersection

typedef enum {
    SHAPE_SPHERE,
    SHAPE_TRIANGLE,
    SHAPE_BOX,
    SHAPE_MESH
} shape_type;

struct Shape_intersection {
public:
    double t = INTERSECT_MAX_T;
    Vec3 point;
    Vec3 normal;
    bool normal_facing_out = true;
    Orthnormal_basis local_space;

    Shape_intersection() {};

    void set_primitive_uid(double uid) {
        m_primitive_uid = uid;
    }

    double get_primitive_uid() const {
        return m_primitive_uid;
    }

    const Shape* get_shape() const {
        return m_shape;
    };

    void set_shape(const Shape* shape) {
        m_shape = shape;
    }

    const Material* get_material() const {
        return m_material;
    };

    void set_material(const Material* material) {
        m_material = material;
    };

    // Sample bsdf, stored in material
    Bsdf_sample sample(const Vec3& wo, const Vec2& sample) const {
        return m_material->sample(wo, *this, sample);
    };

    // Already have wo, wi, just compute the value, no need to sample a wi
    Vec3 bsdf_value(const Vec3& wo, const Vec3& wi) const {
        return m_material->value(wo, wi, *this);
    }

    double bsdf_pdf(const Vec3& wo, const Vec3& wi) const {
        return m_material->pdf(wo, wi, *this);
    }

    Vec3 emitted() const {
        return m_material->emitted();
    }

    Ray cast_ray_towards(const Vec3& target) const {
        // Start slightly above surface to avoid potential self intersection
        Vec3 origin = point + normal * RAY_OFFSET;
        return Ray{origin, (target - origin).normalized()};
    }

    void set_normal_orientation(const Vec3& ray_direction) {
        // Just check if the dot product of the ray is positive, which means the angle
        // between the two vectors is acute
        normal_facing_out = normal.dot(ray_direction) > 0;
    }

private:
    double m_primitive_uid;
    const Shape* m_shape;
    const Material* m_material; // just access-only. Should not modify a material
};

struct Surface_sample {
    Vec3 point;
    Vec3 normal;
    double pdf;
    
};

// Using this only for spherical lights for now
struct Solid_angle_sample {
    Vec3 direction;
    double dist;
    double pdf;
};

struct Shape {
    virtual ~Shape() = default;

    Aabb get_bounding_box() const {
        // This is interesting. After world space transformation,
        // the shape could be rotated all sorts of ways, so its
        // min and max points are not so predictable. We need to
        // recompute them

        Aabb local_box = get_bounding_box_local();

        Vec3 corners[8] = {
            {local_box.min.x, local_box.min.y, local_box.min.z},
            {local_box.min.x, local_box.min.y, local_box.max.z},
            {local_box.min.x, local_box.max.y, local_box.min.z},
            {local_box.min.x, local_box.max.y, local_box.max.z},
            {local_box.max.x, local_box.min.y, local_box.min.z},
            {local_box.max.x, local_box.min.y, local_box.max.z},
            {local_box.max.x, local_box.max.y, local_box.min.z},
            {local_box.max.x, local_box.max.y, local_box.max.z}
        };

        Vec3 p = m_local_to_world(corners[0]);
        Vec3 world_box_min = p;
        Vec3 world_box_max = p;

        for (int i = 1; i < 8; ++i) {
            p = m_local_to_world(corners[i]);

            world_box_min.x = std::min(world_box_min.x, p.x);
            world_box_min.y = std::min(world_box_min.y, p.y);
            world_box_min.z = std::min(world_box_min.z, p.z);

            world_box_max.x = std::max(world_box_max.x, p.x);
            world_box_max.y = std::max(world_box_max.y, p.y);
            world_box_max.z = std::max(world_box_max.z, p.z);
        }

        return Aabb{world_box_min, world_box_max};
    }

    bool intersect_t(const Ray& ray, double& t) const {
        Ray local_ray = m_world_to_local(ray);
        return intersect_t_local(local_ray, t);
    }

    bool intersect(const Ray& ray, Shape_intersection& intersection) const {
        // Given intersect_local, all we need to do in general is 
        // map r to local space, find intersection in clean local space,
        // then map intersection to world space

        Ray local_ray = m_world_to_local(ray);

        if (!intersect_local(local_ray, intersection)) {
            return false;
        }

        intersection.point = m_local_to_world(intersection.point);
        intersection.normal = (m_world_to_local.linear.transpose() * intersection.normal).normalized();
        intersection.local_space = Orthnormal_basis(intersection.normal);
        intersection.set_material(m_material.get());
        if (m_type != SHAPE_MESH) {
            intersection.set_primitive_uid(m_uid);
        }

        return true;
    }

    Surface_sample sample_surface(const Vec2& sample) const {
        Surface_sample local = sample_surface_local(sample);
        return Surface_sample {
            m_local_to_world(local.point),
            (m_world_to_local.linear.transpose() * local.normal).normalized(),
            local.pdf
        };
    }

    double surface_area() const {
        return m_surface_area;
    }

    void set_material(std::unique_ptr<Material> material) {
        m_material = std::move(material);
    }

    const Material* get_material() const {
        return m_material.get();
    }

    virtual Aabb get_bounding_box_local() const = 0;
    // No need for a local variant, so we can call this directly
    // the parameter t is invariant under affine transformation
    virtual bool intersect_t_local(const Ray& r, double& t) const = 0;
    virtual bool intersect_local(const Ray& r, Shape_intersection& intersection) const = 0;
    virtual Surface_sample sample_surface_local(const Vec2& sample) const = 0;

    // No need to do this local -> world space conversion for this
    // Doesn't make things easier and probably only going to be 
    // implemented fully by Sphere
    virtual Solid_angle_sample sample_solid_angle_world(const Vec3& x, const Vec2& sample) const = 0;
    virtual double pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const = 0;

    Transform m_world_to_local;
    Transform m_local_to_world;
    std::unique_ptr<Material> m_material;
    double m_surface_area;
    double m_uid = global_primitive_count++;
    shape_type m_type;
};

struct Sphere : public Shape {
    Sphere(const Vec3& position, double radius) : m_center(position), m_radius(radius) {
        // Build our world to local transform to map to canonical form
        // x^2 + y^2 + z^2 = 1
        
        // Scale to radius, then shift to position
        m_local_to_world = translate_transform(position) *
                           scale_transform(Vec3{radius, radius, radius});

        m_world_to_local = m_local_to_world.inverse();

        m_surface_area = 4.0 * PI * radius * radius;

        m_type = SHAPE_SPHERE;
    };

    Aabb get_bounding_box_local() const;
    bool intersect_t_local(const Ray& r, double& t) const;
    bool intersect_local(const Ray& r, Shape_intersection& intersection) const;
    Surface_sample sample_surface_local(const Vec2& sample) const;
    Solid_angle_sample sample_solid_angle_world(const Vec3& x, const Vec2& sample) const;
    double pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const;

    Vec3 m_center;
    double m_radius;
};

struct Triangle : public Shape {
    Triangle(const Vec3& vertex_1, const Vec3& vertex_2, const Vec3& vertex_3) {
        // Canonical form is triangle with vertices at CCW (0,0,0), (0,1,0), (1,0,0)
        
        Vec3 x_axis = vertex_3 - vertex_1;
        Vec3 y_axis = vertex_2 - vertex_1;
        Vec3 z_axis = x_axis.cross(y_axis).normalized();

        Vec3 offset = vertex_1;

        m_local_to_world = Transform{
            Mat3{
                x_axis.x, y_axis.x, z_axis.x,
                x_axis.y, y_axis.y, z_axis.y,
                x_axis.z, y_axis.z, z_axis.z
            }, 
            offset
        };
        m_world_to_local = m_local_to_world.inverse();

        m_surface_area = 0.5 * y_axis.cross(x_axis).length();

        m_type = SHAPE_TRIANGLE;
    };

    Aabb get_bounding_box_local() const;
    bool intersect_t_local(const Ray& r, double& t) const;
    bool intersect_local(const Ray& r, Shape_intersection& intersection) const;
    Surface_sample sample_surface_local(const Vec2& sample) const;
    Solid_angle_sample sample_solid_angle_world(const Vec3& x, const Vec2& sample) const;
    double pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const;
};

struct Box : public Shape {
    Box(const Vec3& min, const Vec3& max, const Vec3& rotation) {
        // Canonical form is AABB with min at (0,0,0) and max at (1,1,1)

        m_local_to_world = translate_transform(min) * rotate_transform(rotation) * scale_transform(max - min);
        m_world_to_local = m_local_to_world.inverse();

        Vec3 d = max - min;
        m_dimensions = d;
        m_surface_area = 2.0 * (d.x * d.y + d.x * d.z + d.y * d.z);

        m_type = SHAPE_BOX;
    }

    Aabb get_bounding_box_local() const;
    bool intersect_t_local(const Ray& r, double& t) const;
    bool intersect_local(const Ray& r, Shape_intersection& intersection) const;
    Surface_sample sample_surface_local(const Vec2& sample) const;
    Solid_angle_sample sample_solid_angle_world(const Vec3& x, const Vec2& sample) const;
    double pdf_solid_angle_world(const Vec3& x, const Vec3& direction) const;

    Vec3 m_dimensions;
};

#endif /* SHAPE_HH */