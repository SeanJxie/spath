#ifndef IMAGE_HH
#define IMAGE_HH

#include <vector>
#include <iostream>
#include <algorithm>

#include "stb_image_write.h"

struct Image {
    Image(unsigned int width, unsigned int height) 
        : m_width(width), m_height(height) { m_data.resize(width * height * 3, 0); }
    void write_pixel(unsigned int i, unsigned int j, char r, char g, char b);
    void save_image_png(const char* filename) const;
    void clear();

    unsigned int m_width, m_height;

private:
    std::vector<char> m_data;
};



#endif /* IMAGE_HH */