#pragma once

#include "Filters/Filter.h"

/**
 * @brief Greyscale colour correction filter.
 *
 * Converts an RGB image to greyscale using the luminance-weighted formula:
 *
 *      grey = 0.2126R + 0.7152G + 0.0722B
 *
 * The computed greyscale value replaces the R, G, and B channels so that
 * the image remains a 3-channel image. If the input image already has a
 * single channel (greyscale), the filter leaves it unchanged.
 *
 * This filter operates in-place on the provided Image object.
 */
class GreyscaleFilter : public Filter {
public:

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