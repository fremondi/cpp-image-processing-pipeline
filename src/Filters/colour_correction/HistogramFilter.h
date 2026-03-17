#pragma once

#include "Filters/Filter.h"
#include <string>

// Forward declaration
class Image;

/**
 * @brief Histogram equalisation filter for greyscale and RGB images.
 *
 * Greyscale images:
 *   - apply histogram equalisation directly on intensity values.
 *
 * RGB images:
 *   - convert to a colour space such as HSV,
 *   - equalise the intensity/value channel,
 *   - convert back to RGB.
 */
class HistogramFilter : public Filter {
public:
    /**
     * @brief Construct a histogram equalisation filter.
     * @param colourspace Colour space used for RGB images ("HSV" by default).
     */
    explicit HistogramFilter(const std::string& colourspace = "HSV");

    /**
     * @brief Apply histogram equalisation to the given image in-place.
     * @param image The image to modify.
     */
    void apply(Image& image) override;

    /**
     * @brief Human-readable filter name.
     * @return Filter name string.
     */
    std::string name() const override;

private:
    std::string colourspace_;
};