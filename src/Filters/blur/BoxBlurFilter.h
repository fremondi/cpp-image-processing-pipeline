#pragma once

#include "BlurFilter.h"

class BoxBlurFilter : public BlurFilter {
public:
    explicit BoxBlurFilter(int kernelSize);
    
    void apply(Image& image) override;
    std::string name() const override { return "BoxBlur"; }
};