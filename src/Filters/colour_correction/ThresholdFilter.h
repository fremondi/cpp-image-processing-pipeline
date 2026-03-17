#pragma once

#include <string>
#include "Filters/Filter.h" // We still need the base Filter class

// Forward declaration since we only use Image by reference
class Image;

/**
 * @brief Threshold filter: binarises the image.
 * @param threshold   Cut-off value in [0, 255].
 * @param colourspace "HSV" (default) or "HSL". Ignored for greyscale images.
 */
class ThresholdFilter : public Filter {
public:
    ThresholdFilter(int threshold,
                    const std::string& colourspace = "HSV");

    void apply(Image& image) override;
    
    // Implemented inline since it's just returning a static string
    std::string name() const override { return "Threshold"; }

private:
    int         threshold_;
    std::string colourspace_;
};