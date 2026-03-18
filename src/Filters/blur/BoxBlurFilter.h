#pragma once

#include "BlurFilter.h"

/**
 * @brief A spatial filter that applies a uniform mean blur to an image.
 *
 * Inheriting from BlurFilter, this class implements a standard box blur 
 * using a dynamically generated, uniformly weighted convolution kernel. 
 * While computationally efficient, this filter applies equal weight to all 
 * pixels within the kernel radius, which can result in a harsher, slightly 
 * "blockier" blur compared to a Gaussian filter.
 */
class BoxBlurFilter : public BlurFilter {
public:
    explicit BoxBlurFilter(int kernelSize);
    
    void apply(Image& image) override;
    std::string name() const override { return "BoxBlur"; }
};