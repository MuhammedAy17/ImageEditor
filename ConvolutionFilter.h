//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_CONVOLUTIONFILTER_H
#define IMAGE_EDITOR_CONVOLUTIONFILTER_H

#include "Filter.h"



class ConvolutionFilter : public Filter {
public:
    ConvolutionFilter(const vector<float>& kernel, int kernelWidth, int kernelHeight)
            : m_kernel(kernel), m_kernelWidth(kernelWidth), m_kernelHeight(kernelHeight) {}

    //No need for it - the implementation is only to prevent it from being pure virtual
    void apply(Image& img) override { convolve(img); }


protected:
    //It slides the kernel over every pixel of the picture,
    //multiplies-and-adds the neighbouring pixels ( a convolution )
    void convolve(Image& img);

    vector<float> m_kernel;
    int m_kernelWidth, m_kernelHeight;
};


#endif //IMAGE_EDITOR_CONVOLUTIONFILTER_H
