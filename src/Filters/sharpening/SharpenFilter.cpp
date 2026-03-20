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

namespace {

void applyGreyscaleSharpen(Image& image)
{
    const int width = image.width();
    const int height = image.height();
    const unsigned char* src = image.data();
    Image result(width, height, 1);
    unsigned char* dst = result.data();

    for (int y = 0; y < height; ++y) {
        const int northY = std::max(y - 1, 0);
        const int southY = std::min(y + 1, height - 1);

        for (int x = 0; x < width; ++x) {
            const int westX = std::max(x - 1, 0);
            const int eastX = std::min(x + 1, width - 1);

            const int center = src[y * width + x];
            const int north = src[northY * width + x];
            const int south = src[southY * width + x];
            const int west = src[y * width + westX];
            const int east = src[y * width + eastX];

            // The fixed 3x3 Laplacian only touches the four axial neighbours,
            // so a direct implementation avoids the generic kernel machinery.
            const int edgeResponse = std::clamp(
                (4 * center) - north - south - west - east,
                0,
                255
            );

            dst[y * width + x] = static_cast<unsigned char>(
                std::clamp(center + edgeResponse, 0, 255)
            );
        }
    }

    image = std::move(result);
}

} // namespace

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

    if (image.channels() == 1) {
        applyGreyscaleSharpen(image);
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
