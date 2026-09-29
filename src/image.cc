#include "image.hh"

void Image::write_pixel(unsigned int i, unsigned int j, char r, char g, char b) {
    unsigned int offset = (j + m_width * i) * 3;
    m_data[offset + 0] = r;
    m_data[offset + 1] = g;
    m_data[offset + 2] = b;
}

void Image::save_image_png(const char* filename) const {
    if (stbi_write_png(filename, m_width, m_height, 3, m_data.data(), m_width * 3) == 0) {
        std::cout << "Could not save image as PNG." << std::endl;
    }
}

void Image::clear() {
    std::fill(m_data.begin(), m_data.end(), 0);
}