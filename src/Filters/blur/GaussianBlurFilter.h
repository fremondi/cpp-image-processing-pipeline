#pragma once

#include "BlurFilter.h"

/**
 * @brief A spatial filter that applies a Gaussian blur to an image.
 *
 * Inheriting from BlurFilter, this class performs a convolution using a 
 * kernel generated from a 2D Gaussian distribution. Unlike a box blur, 
 * which weights all neighboring pixels equally, a Gaussian blur assigns 
 * the highest weight to the central pixel, with weights tapering off 
 * exponentially toward the edges of the kernel. This produces a much 
 * smoother, more natural-looking blur that excels at reducing high-frequency 
 * noise while better preserving apparent image boundaries.
 */
class GaussianBlurFilter : public BlurFilter {
public:
    GaussianBlurFilter(int kernelSize, float stdev);
    
    void apply(Image& image) override;
    std::string name() const override { return "GaussianBlur"; }
    
    float stdev() const { return stdev_; }

private:
    float stdev_;
};