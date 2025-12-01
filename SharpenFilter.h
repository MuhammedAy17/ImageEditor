//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_SHARPENFILTER_H
#define IMAGE_EDITOR_SHARPENFILTER_H

#include "Filter.h"
#include "BoxBlurFilter.h"

class SharpenFilter : public Filter {
public:
    explicit SharpenFilter(float sharpAmount = 1.0f, int radius = 2)
        :m_sharpAmount(sharpAmount),m_radius(radius){}

    void apply(Image& img) override;

private:
    float m_sharpAmount;
    int   m_radius;
};


#endif //IMAGE_EDITOR_SHARPENFILTER_H
