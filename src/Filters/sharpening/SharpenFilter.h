#ifndef SHARPEN_FILTER_H
#define SHARPEN_FILTER_H

#include "../Filter.h"
#include "../../Image/Image.h"

/**
 * @brief Applies a sharpening effect to an image.
 *
 * The filter enhances edges by combining the original image
 * with a Laplacian-based edge response.
 */
class SharpenFilter : public Filter {
public:

    /**
     * @brief Apply sharpen filter to the image (in-place).
     */
    void apply(Image& image) override;

    /**
     * @brief Get filter name.
     */
    std::string name() const override;
};

#endif