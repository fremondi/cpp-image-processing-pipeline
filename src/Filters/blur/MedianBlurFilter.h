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
 * @brief A non-linear spatial filter that applies a median blur to an image.
 *
 * Inheriting from BlurFilter, this class replaces each pixel with the median 
 * color value of its neighboring pixels within a specified square kernel. Because 
 * it selects an actual existing pixel value from the neighborhood rather than 
 * calculating a mathematical average, the median filter is highly effective at 
 * eliminating impulse noise (such as "salt and pepper" noise) while excellently 
 * preserving sharp edges—a distinct advantage over linear Box or Gaussian blurs.
 */
class MedianBlurFilter : public BlurFilter {
public:
    explicit MedianBlurFilter(int kernelSize);
    
    void apply(Image& image) override;
    std::string name() const override { return "MedianBlur"; }
};