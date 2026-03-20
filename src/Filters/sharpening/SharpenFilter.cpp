// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "SharpenFilter.h"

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

void applyInterleavedSharpen(Image& image)
{
    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const int rowStride = width * channels;
    const unsigned char* src = image.data();
    Image result(width, height, channels);
    unsigned char* dst = result.data();

    for (int y = 0; y < height; ++y) {
        const int northY = std::max(y - 1, 0);
        const int southY = std::min(y + 1, height - 1);
        const int rowBase = y * rowStride;
        const int northBase = northY * rowStride;
        const int southBase = southY * rowStride;

        for (int x = 0; x < width; ++x) {
            const int westX = std::max(x - 1, 0);
            const int eastX = std::min(x + 1, width - 1);
            const int pixelBase = rowBase + x * channels;
            const int westBase = rowBase + westX * channels;
            const int eastBase = rowBase + eastX * channels;
            const int northPixelBase = northBase + x * channels;
            const int southPixelBase = southBase + x * channels;

            for (int c = 0; c < channels; ++c) {
                const int center = src[pixelBase + c];
                const int north = src[northPixelBase + c];
                const int south = src[southPixelBase + c];
                const int west = src[westBase + c];
                const int east = src[eastBase + c];

                const int edgeResponse = std::clamp(
                    (4 * center) - north - south - west - east,
                    0,
                    255
                );

                dst[pixelBase + c] = static_cast<unsigned char>(
                    std::clamp(center + edgeResponse, 0, 255)
                );
            }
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

    applyInterleavedSharpen(image);
}

/**
 * @brief Get filter name.
 */
std::string SharpenFilter::name() const
{
    return "sharpen";
}
