//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_ADJUSTMENTS_H
#define IMAGE_EDITOR_ADJUSTMENTS_H

#include "Filter.h"
#include <algorithm>


class Brightness : public Filter
{
public:
    explicit Brightness(float value):m_value(value){};
    void apply(Image& img)  override;

private:
    // value ∈ [-1, 1]
    float m_value;   // signed offset
};

class Contrast : public Filter
{
public:
    explicit Contrast(float value):m_value(value){};
    void apply(Image& img) override;

private:
    // value ∈ [-1,  inf)
    float m_value;   // gain factor (0=no change, 1=+100 %)
};

class Saturation : public Filter
{
public:
    explicit Saturation(float value):m_value(value){};
    void apply(Image& img) override;

private:
    // value ∈ [-1,  inf)
    float m_value;   // gain (0=no change, 1=+100 %)
};


#endif //IMAGE_EDITOR_ADJUSTMENTS_H
