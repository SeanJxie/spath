#include "bsdf.hh"
#include "shape.hh"


void Mixed_bsdf::add_bsdf(std::unique_ptr<Bsdf> bsdf) {
    m_bsdfs.push_back(std::move(bsdf));
    ++m_num;
    m_inv_num = 1.0 / m_num;
}

Bsdf_sample Mixed_bsdf::sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
    
    // This is "uniform mixing"
    int choice = std::min(static_cast<int>(sample.x * m_num), m_num - 1);

    // Now we need to remap the sample by scaling it by m_num since otherwise, 
    // choices will only get a subset of [0, 1) for the sample.x 
    // for example, for 2 bsdfs, first choice will get sample.x in [0, 0.5) and second will get [0.5, 1)
    Vec2 sample_remapped = {sample.x * m_num - choice, sample.y};

    Bsdf_sample chosen_sample = m_bsdfs[choice]->sample(wo, intersection, sample_remapped);

    // Adjust the sample since we are chosing from a sample from a BSDF, 
    // which was chosen out of many other BSDFs, as opposed to just sampling
    // a single BSDF, so the PDF is different
    if (chosen_sample.uses_delta_distribution) {
        chosen_sample.pdf *= m_inv_num;
    } else {
        // Mix the BSDF values probabilistically
        chosen_sample.value = value(wo, chosen_sample.wi, intersection);
        chosen_sample.pdf = pdf(wo, chosen_sample.wi, intersection);
    }

    return chosen_sample;
}

Vec3 Mixed_bsdf::value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    // Add all the BSDF values
    // The PDFs will account for the normalization
    Vec3 out = m_bsdfs[0]->value(wo, wi, intersection);

    for (int i = 1; i < m_num; ++i) {
        out = out + m_bsdfs[i]->value(wo, wi, intersection);
    }

    return out;
}

double Mixed_bsdf::pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    // Equally weigh all PDFs
    double out = m_bsdfs[0]->pdf(wo, wi, intersection);

    for (int i = 1; i < m_num; ++i) {
        out += m_bsdfs[i]->pdf(wo, wi, intersection);
    }

    return out * m_inv_num;
}

Bsdf_sample Lambertian_bsdf::sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
    Bsdf_sample out{};

    // This is local with normal (0, 0, 1). Before we send it out for use in the integrator,
    // we need to transform it to world space
    Vec3 local_wi = map_to_cosine_weighted_unit_hemisphere(sample);

    out.wi = intersection.local_space.to_world(local_wi);
    out.value = value(wo, out.wi, intersection); // for lambertian, inputs don't matter
    out.pdf = pdf(wo, out.wi, intersection);
    out.uses_delta_distribution = false;

    return out;
}

Vec3 Lambertian_bsdf::value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    return m_albedo * INV_PI;
}

double Lambertian_bsdf::pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    return intersection.normal.dot(wi) * INV_PI;
}

Bsdf_sample Mirror_bsdf::sample(const Vec3& wo, const Shape_intersection& intersection, const Vec2& sample) const {
    Bsdf_sample out{};

    // Perfect reflection
    out.wi = wo.neg().reflect(intersection.normal);
    out.uses_delta_distribution = true;
    double cos_theta = std::abs(intersection.normal.dot(out.wi));
    if (cos_theta == 0.0) {
        return out;
    }
    out.value = m_reflectance * (1.0 / cos_theta);
    out.pdf = 1.0; 
    

    return out;
}

Vec3 Mirror_bsdf::value(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    return VEC3_ZERO;
}

double Mirror_bsdf::pdf(const Vec3& wo, const Vec3& wi, const Shape_intersection& intersection) const {
    return 0.0; // "PDF" of choosing the reflected direction is 100%!
}