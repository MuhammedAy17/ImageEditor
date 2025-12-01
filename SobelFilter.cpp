//
// Created by Muham on 5/13/2025.
//

#include "SobelFilter.h"
#include <cmath>
#include <algorithm>

const std::vector<float> kernelX = {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
};
const std::vector<float> kernelY = {
        -1, -2, -1,
        0,  0,  0,
        1,  2,  1
};

void SobelFilter::apply(Image &img) {
    Image gx = img;
    Image gy = img;
    //apply horizontal and vertical changes
    ConvolutionFilter(kernelX, 3, 3).apply(gx);
    ConvolutionFilter(kernelY, 3, 3).apply(gy);

    vector<float>& dst = img.getData();
    vector<float>& dx  = gx.getData();
    vector<float>& dy  = gy.getData();

    for (size_t i = 0; i < dst.size(); i++)
    {
        //convert derivatves into one scalar - think of it as euclidean distance
        float v = sqrt(dx[i] * dx[i] + dy[i] * dy[i]);
        //make sure values are between[0,1]
        dst[i] = clamp(v, 0.0f, 1.0f);
    }
}
