#ifndef SHARPEN_FILTER_H
#define SHARPEN_FILTER_H

#include "Filter.h"
#include "Image.h"

class SharpenFilter : public Filter {
public:

    // Apply sharpening filter to image
    void apply(Image& image) override;

};

#endif