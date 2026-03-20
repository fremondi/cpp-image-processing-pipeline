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

    // The combine step is a straight row-major buffer walk, so raw pointers
    // avoid repeating bounds checks and index recomputation for every byte.
    const std::size_t pixelCount = image.size();
    const unsigned char* originalPixels = original.data();
    unsigned char* sharpenedPixels = image.data();

    for (std::size_t index = 0; index < pixelCount; ++index) {
        const int value =
            static_cast<int>(originalPixels[index]) +
            static_cast<int>(sharpenedPixels[index]);

        sharpenedPixels[index] = static_cast<unsigned char>(
            std::clamp(value, 0, 255)
        );
    }
}

/**
 * @brief Get filter name.
 */
std::string SharpenFilter::name() const
{
    return "sharpen";
}
