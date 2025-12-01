//
// Created by Muham on 5/13/2025.
//

#include <iostream>
#include "BoxBlurFilter.h"

BoxBlurFilter::BoxBlurFilter(int w, int h)
        : ConvolutionFilter(vector<float>(w * h, 1.0f / (float)(w * h)), w, h)
{}

void BoxBlurFilter::apply(Image& img) {
    convolve(img);
}
