// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "BlurFilter.h"

#include <vector>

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

private:
    std::vector<float> flatKernel_;
};
