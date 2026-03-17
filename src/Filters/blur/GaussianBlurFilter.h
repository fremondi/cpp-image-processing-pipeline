#pragma once

#include "BlurFilter.h"

class GaussianBlurFilter : public BlurFilter {
public:
    GaussianBlurFilter(int kernelSize, float stdev);
    
    void apply(Image& image) override;
    std::string name() const override { return "GaussianBlur"; }
    
    float stdev() const { return stdev_; }

private:
    float stdev_;
};