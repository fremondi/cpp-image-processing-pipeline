#ifndef SHARPEN_FILTER_H
#define SHARPEN_FILTER_H

#include "../Filter.h"
#include "../../Image/Image.h"

class SharpenFilter : public Filter {
public:

    void apply(Image& image) override;

    std::string name() const override;
};

#endif