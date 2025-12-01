//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_BOXBLURFILTER_H
#define IMAGE_EDITOR_BOXBLURFILTER_H

#include "ConvolutionFilter.h"


class BoxBlurFilter : public ConvolutionFilter {
public:
    BoxBlurFilter(int w, int h);

    void apply(Image &img) override;

};

#endif //IMAGE_EDITOR_BOXBLURFILTER_H
