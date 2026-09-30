#include "image.hh"

void Image::add_pixel_sample(unsigned int i, unsigned int j, const Vec3& radiance) {
    unsigned int offset = (j + m_width * i) * 3;
    m_data[offset + 0] += radiance.x;
    m_data[offset + 1] += radiance.y;
    m_data[offset + 2] += radiance.z;
}

void Image::save_image_png(const char* filename) const {
    // if (stbi_write_png(filename, m_width, m_height, 3, m_data.data(), m_width * 3) == 0) {
    //     std::cout << "Could not save image as PNG." << std::endl;
    // }
}

void Image::save_image_raw(const char* filename, int samples) const {
    std::vector<double> buffer_copy(m_data);

    double inv = 1.0 / samples;
    for (int i = 0; i < buffer_copy.size(); ++i) {
        buffer_copy[i] *= inv;
    }

    std::ofstream raw_file(filename, std::ios::binary);
    raw_file.write(reinterpret_cast<const char*>(buffer_copy.data()), buffer_copy.size() * sizeof(double));
}

void Image::normalize(int samples_per_pixel) {
    double inv = 1.0 / samples_per_pixel;
    for (int i = 0; i < m_data.size(); ++i) {
        m_data[i] *= inv;
    }
}

void Image::clear() {
    std::fill(m_data.begin(), m_data.end(), 0.0);
}