#ifndef IMAGE_HH
#define IMAGE_HH

#include <vector>
#include <cstdint>
#include <iostream>
#include <algorithm>
#include <fstream>

#include "stb_image_write.hh"

#include "vector.hh"

struct Image {
    Image(unsigned int width, unsigned int height) : m_width(width), m_height(height) { 
        m_data.resize(width * height * 3, 0.0); 
    }

    std::vector<double> normalized(int samples_per_pixel) const;
    std::vector<uint8_t> to_rgb8(int samples_per_pixel, double gamma) const;

    void add_pixel_sample(unsigned int i, unsigned int j, const Vec3& radiance);

    void save_image_png(const char* filename, int samples_per_pixel, double gamma) const;

    void clear();

    unsigned int m_width, m_height;

private:
    
    std::vector<double> m_data;
};



#endif /* IMAGE_HH */