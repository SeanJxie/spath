#ifndef IMAGE_HH
#define IMAGE_HH

#include <vector>
#include <iostream>
#include <algorithm>
#include <fstream>

#include "stb_image_write.h"

#include "vector.hh"

struct Image {
    Image(unsigned int width, unsigned int height) 
        : m_width(width), m_height(height) 
        { 
            m_data.resize(width * height * 3, 0.0); 
        }

    // Write to image buffer

    void add_pixel_sample(unsigned int i, unsigned int j, const Vec3& radiance);

    void save_image_png(const char* filename) const;
    
    // A "raw" image is just dumping all the bytes into a file, space seperated, and newlines on each row
    // samples parameter is for normalizing by sample if needed
    void save_image_raw(const char* filename, int samples) const;

    void normalize(int samples_per_pixel);

    void clear();

    unsigned int m_width, m_height;

private:
    std::vector<double> m_data;
};



#endif /* IMAGE_HH */