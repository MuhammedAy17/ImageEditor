//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_SOBELFILTER_H
#define IMAGE_EDITOR_SOBELFILTER_H

#include "Filter.h"
#include "ConvolutionFilter.h"

class SobelFilter : public Filter{
public:
    void apply(Image& img) override;

};


#endif //IMAGE_EDITOR_SOBELFILTER_H
