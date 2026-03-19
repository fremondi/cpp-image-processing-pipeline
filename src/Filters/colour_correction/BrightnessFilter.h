// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "Filters/Filter.h"

/**
 * @brief A color correction filter that adjusts the overall brightness of an image.
 *
 * Inheriting from Filter, this class modifies the luminance of an image.
 * It supports two modes of operation: a manual mode where a fixed, user-defined 
 * offset is added to the pixel values, and an automatic mode that calculates 
 * the optimal brightness adjustment dynamically based on the image's current state.
 */

class BrightnessFilter : public Filter {
public:
    /*
        Construct the filter in manual mode using a fixed brightness offset.
    */
    explicit BrightnessFilter(int offset);

    /*
        Construct the filter in automatic mode.
    */
    BrightnessFilter();

    /*
        Apply the configured brightness adjustment in-place.
    */
    void apply(Image& image) override;

    /*
        Return a human-readable filter name.
    */
    std::string name() const override { return "Brightness"; }

private:
    int offset_ = 0;
    bool autoMode_ = false;
};
