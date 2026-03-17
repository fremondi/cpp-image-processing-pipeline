#pragma once

#include "BlurFilter.h"

class MedianBlurFilter : public BlurFilter {
public:
    explicit MedianBlurFilter(int kernelSize);
    
    void apply(Image& image) override;
    std::string name() const override { return "MedianBlur"; }
};