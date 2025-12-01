//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_IMAGE_H
#define IMAGE_EDITOR_IMAGE_H

#include <vector>
#include <string>
#include <cstdint>
#include <stdexcept>

using namespace std;
class Image {
public:
    Image() = default;
    Image(int width, int height, int channel, const vector<float>& data)
            : m_width(width), m_height(height), m_channelCount(channel), m_data(data) {}

    // Load & save Image
    static Image load(const string& path);
    void save(const string& path) const;

    // Accessors
    int getWidth()  const;
    int getHeight() const;
    int getChannelCount() const;
    vector<float>& getData();

    float getPixel(int x, int y, int c) const;
    void  setPixel(int x, int y, int c, float v);


private:
    int m_width, m_height, m_channelCount;
    //we keep the values in data between[0,1] so we can avoid dealing with overflows and underflows
    // + we can parse all types of images  ( 8-bit PNG, 16-but HDR ) or any kind using the same functions
    // when we write back to an image we multiply by 256
    // 0 = black , 1 = full white
    vector<float> m_data; // size = width* height * channel, [0,1] values

};


#endif //IMAGE_EDITOR_IMAGE_H
