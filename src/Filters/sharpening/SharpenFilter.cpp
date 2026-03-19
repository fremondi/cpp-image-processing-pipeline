// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "SharpenFilter.h"
#include "../../Utils/Kernel.h"
#include "../../Utils/Convolution.h"

#include <algorithm>

/**
 * @brief Apply sharpening effect to the image (in-place).
 *
 * Uses a Laplacian kernel to extract edge information and
 * combines it with the original image. Results are clamped
 * to the valid range [0, 255].
 */
void SharpenFilter::apply(Image& image)
{
    if (image.empty()) {
        return;
    }

    // Preserve original image
    Image original = image;

    // Get Laplacian kernel
    auto kernel = Kernel::laplacian();

    // Apply convolution (image now contains edge response)
    Convolution::apply(image, kernel);

    // Combine original image with edge response
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            for (int c = 0; c < image.channels(); ++c) {

                int value =
                    static_cast<int>(original.at(x,y,c)) +
                    static_cast<int>(image.at(x,y,c));

                value = std::clamp(value, 0, 255);

                image.at(x,y,c) =
                    static_cast<unsigned char>(value);
            }
        }
    }
}

/**
 * @brief Get filter name.
 */
std::string SharpenFilter::name() const
{
    return "sharpen";
}