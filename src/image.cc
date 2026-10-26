#include "image.hh"

std::vector<double> Image::normalized(int samples_per_pixel) const {    
    std::vector<double> normalized_data(m_data.size());
    double inv = 1.0 / samples_per_pixel;

    for (int i = 0; i < m_data.size(); ++i) {
        normalized_data[i] = m_data[i] * inv;
    }

    return normalized_data;
}

std::vector<uint8_t> Image::to_rgb8(int samples_per_pixel, double gamma) const {
    size_t n = m_data.size();

    std::vector<double> normalized_data = normalized(samples_per_pixel);
    std::vector<uint8_t> rgb8_data(n);

    double inv_gamma = 1.0 / gamma;
    double gamma_corrected;
    double clamped;

    for (int i = 0; i < n; ++i) {
        gamma_corrected = std::pow(normalized_data[i], inv_gamma);
        clamped = std::clamp(gamma_corrected, 0.0, 1.0);
        rgb8_data[i] = static_cast<uint8_t>(clamped * 255.0);
    }

    return rgb8_data;
}

void Image::add_pixel_sample(unsigned int i, unsigned int j, const Vec3& radiance) {
    unsigned int offset = (j + m_width * i) * 3;
    m_data[offset + 0] += radiance.x;
    m_data[offset + 1] += radiance.y;
    m_data[offset + 2] += radiance.z;
}


void Image::save_image_png(const char* filename, int samples_per_pixel, double gamma) const { 
    std::cout << "Trying to save image as " << filename << std::endl;   
    std::vector<uint8_t> rgb8_data = to_rgb8(samples_per_pixel, gamma);

    if (stbi_write_png(filename, m_width, m_height, 3, rgb8_data.data(), m_width * 3) == 0) {
        std::cout << "Could not save image as PNG." << std::endl;
    }
}

void Image::clear() {
    std::fill(m_data.begin(), m_data.end(), 0.0);
}