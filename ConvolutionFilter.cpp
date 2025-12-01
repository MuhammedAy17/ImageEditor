//
// Created by Muham on 5/13/2025.
//

#include <algorithm>
#include "ConvolutionFilter.h"

// Reminder for me : The centre element of the kernel always sits on the pixel we are computing.
// Everything else in the kernel reaches out around it

void ConvolutionFilter::convolve(Image &img) {
    int w = img.getWidth();
    int h = img.getHeight();
    int ch = img.getChannelCount();
    Image src = img;
    const int rx = m_kernelWidth / 2;   // horizontal radius for BoxBlur - for neighbor calculation
    const int ry = m_kernelHeight / 2;   // vertical radius for BoxBlur - for neighbor calculation

    vector<float> out(w * h * ch);
    // loop over each pixel
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            for (int c = 0; c < ch; c++) {
                float sum = 0.f;
                // for each pixel walk over the kernel area
                for (int ky = 0; ky < m_kernelHeight; ky++) {
                    for (int kx = 0; kx < m_kernelWidth; kx++) {
                        // convert kernel coordinates to image coordinates
                        int ix = clamp(x + kx - rx, 0, w - 1); //x neighbors - Column
                        int iy = clamp(y + ky - ry, 0, h - 1);// y neighbors - Row
                        sum += m_kernel[ky * m_kernelWidth + kx] * src.getPixel(iy, ix, c);;
                    }
                }
                //put in result matrix
                out[(y * w + x) * ch + c] = sum;
            }
        }
    }
    img.getData() = std::move(out);

}



