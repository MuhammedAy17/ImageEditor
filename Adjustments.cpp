//
// Created by Muham on 5/13/2025.
//

#include "Adjustments.h"

void Brightness::apply(Image &img) {
    for (float& pixel : img.getData()) {
        pixel = clamp(pixel + m_value, 0.0f, 1.0f);
    }
}

// ( we make the dark darker and bright brighter
void Contrast::apply(Image &img) {
    const float gain = 1.0f + m_value;   // v = 0 → gain 1
    for (float& p : img.getData())
        //Shift the pixel so 0.5 becomes the origin(how far from the middle "0,5") then multiply by gain
        //gain = 1- unchanged, gain > 1 ->more contrast , gain < 1 -> flatter contrast
        p = clamp(0.5f + (p - 0.5f) * gain, 0.0f, 1.0f);

}

//Saturation makes the picture appear more vivid and alive.
void Saturation::apply(Image &img) {
    if (img.getChannelCount() < 3) return; // no color in greyscale
    // the intensity of light for R G B
    float rW = 0.299f, gW = 0.587f, bW = 0.114f;
    int ch = img.getChannelCount();
    vector<float>& d = img.getData();
    int numberOfPixels = (int)(d.size()) / ch;

    for (int i = 0; i < numberOfPixels; ++i)
    {
        float r = d[i * ch];
        float g = d[i * ch + 1];
        float b = d[i * ch + 2];
        //weighted average of R G B
        float gray = rW * r + gW * g + bW * b;  // Weighted Average

        d[i * ch] = clamp(gray + (r - gray) * (1.0f + m_value), 0.0f, 1.0f);
        d[i * ch + 1] = clamp(gray + (g - gray) * (1.0f + m_value), 0.0f, 1.0f);
        d[i * ch + 2] = clamp(gray + (b - gray) * (1.0f + m_value), 0.0f, 1.0f);
    }

}
