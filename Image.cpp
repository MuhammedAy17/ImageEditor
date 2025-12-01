//
// Created by Muham on 5/13/2025.
//

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "Image.h"
#include "ThirdParty//stb_image.h"
#include "ThirdParty/stb_image_write.h"
#include <algorithm>

Image Image::load(const string& path) {
    int w, h, ch;
    //Load the picture into pixels string
    unsigned char* pixels = stbi_load(path.c_str(), &w, &h, &ch, 0);
    if (!pixels) throw runtime_error("Failed to load image: " + path);
    vector<float> data(w * h * ch);
    //apply the operator of "Pixels" for and put the result in data
    //(convert each byte to float in range [0,1] (divide by 255)
    transform(pixels, pixels + w * h * ch, data.begin(),
                   [](unsigned char v){ return v / 255.f;});
    //Free the original pixel buffer
    stbi_image_free(pixels);
    //Load the data and coordinates to our class
    return Image{w, h, ch, data};
}

void Image::save(const string& path) const {
    vector<unsigned char> out(m_data.size());
    //convert each float between [0,1] back to a byte (255)
    transform(m_data.begin(), m_data.end(), out.begin(),
                   [](float v){ return static_cast<unsigned char>(clamp(v,0.f,1.f)*255.f); });
    // step = how many bytes per scanline
    int step = m_width * m_channelCount;
    // dump the buffer ( out ) into the given path
    if (!stbi_write_png(path.c_str(), m_width, m_height, m_channelCount, out.data(), step))
        throw runtime_error("Failed to save image: " + path);
}

float Image::getPixel(int row, int col, int channelIndex) const
{
    row = clamp(row, 0, m_height - 1);
    col = clamp(col, 0, m_width  - 1);
    // we can imagine it as 3D matrix
    return m_data[(row * m_width + col) * m_channelCount + channelIndex];
}

void Image::setPixel(int row, int col, int channelIndex, float val)
{
    row = clamp(row, 0, m_height - 1);
    col = clamp(col, 0, m_width  - 1);

    m_data[(row * m_width + col) * m_channelCount + channelIndex] = val;
}

int Image::getWidth() const {
    return m_width;
}

int Image::getHeight() const {
    return m_height;
}

int Image::getChannelCount() const {
    return m_channelCount;
}

vector<float> &Image::getData() {
    return m_data;
}

