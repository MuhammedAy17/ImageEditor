//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_FILTER_H
#define IMAGE_EDITOR_FILTER_H

#include "Image.h"
#include <memory>

class Filter {
public:
    virtual ~Filter() = default;
    virtual void apply(Image& img) = 0;
};
// we use unique pointer for automatic cleanup
using FilterPtr = unique_ptr<Filter>;

#endif //IMAGE_EDITOR_FILTER_H
