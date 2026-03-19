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
 * @brief Greyscale colour correction filter.
 *
 * Converts an RGB image to greyscale using the luminance-weighted formula:
 *
 *      grey = 0.2126R + 0.7152G + 0.0722B
 *
 * The output is a single-channel greyscale image. RGBA inputs also lose the
 * alpha channel to match the project brief. If the input image already has a
 * single channel (greyscale), the filter leaves it unchanged.
 *
 * This filter operates in-place on the provided Image object.
 */
class GreyscaleFilter : public Filter {
public:
    /**
     * @brief Compute the greyscale luminance for one pixel.
     *
     * This helper centralises the luminance formula so other features that
     * need a per-pixel greyscale value (for example edge detection) do not
     * duplicate the same RGB-to-greyscale logic.
     */
    static unsigned char luminanceAt(const Image& image, int x, int y);

    /**
     * @brief Apply greyscale conversion to the image.
     * @param image The image to modify.
     */
    void apply(Image& image) override;

    /**
     * @brief Human-readable name of the filter.
     */
    std::string name() const override { return "Greyscale"; }
};
