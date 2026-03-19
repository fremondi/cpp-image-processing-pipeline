// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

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