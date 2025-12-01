//
// Created by Muham on 5/13/2025.
//

#include "SharpenFilter.h"
#include <algorithm>


void SharpenFilter::apply(Image &img) {
    Image blurred = img;
    // larger radius boosts boarder edges , larger alpha gives very strong crispness
    // 2*radius + 1 ensures symmetric kernel
    int kernelSize = m_radius * 2 + 1;
    BoxBlurFilter blur(kernelSize, kernelSize);
    blur.apply(blurred);

    // combine original & blurred to boost details */
    vector<float>& dst = img.getData();
    vector<float>& blurredCopy = blurred.getData();

    for (size_t i = 0; i < dst.size(); i++)
    {
        //we find the "detail" by subtracting the blurred from original
        // and make it more detailed by multiplying
        float v = dst[i] + m_sharpAmount * (dst[i] - blurredCopy[i]);
        dst[i] = clamp(v, 0.0f, 1.0f);
    }

}
