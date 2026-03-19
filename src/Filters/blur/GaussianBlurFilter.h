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

/**
 * @brief A spatial filter that applies a Gaussian blur to an image.
 *
 * Inheriting from BlurFilter, this class applies a Gaussian blur using the
 * separability of the Gaussian kernel: one horizontal 1D pass followed by one
 * vertical 1D pass. This produces the same result as convolving with the full
 * 2D Gaussian kernel while reducing the per-pixel work from O(k^2) to O(2k).
 *
 * Unlike a box blur, which weights all neighboring pixels equally, a Gaussian
 * blur assigns the highest weight to the central pixel, with weights tapering
 * off exponentially toward the edges of the kernel. This produces a smoother,
 * more natural-looking blur that excels at reducing high-frequency noise while
 * better preserving apparent image boundaries.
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
