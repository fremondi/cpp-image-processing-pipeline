// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/blur/MedianBlurFilter.h"
#include "Image/Image.h"
#include "Utils/hist_median.h"
#include <array>
#include <algorithm>
#include <stdexcept>
#include <utility> // For std::move

MedianBlurFilter::MedianBlurFilter(int kernelSize) : BlurFilter(kernelSize) {
    // Enforce constraint: kernel size must be a positive odd integer
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("MedianBlurFilter: Kernel size must be a positive odd integer.");
    }
}

void MedianBlurFilter::apply(Image& image) {
    if (image.empty()) {
        return;
    }

    int kSize = kernelSize();
    int offset = kSize / 2;
    int numElements = kSize * kSize;
    
    int width = image.width();
    int height = image.height();
    int channels = image.channels();
    const int rowStride = width * channels;

    // We must write the output to a temporary image to prevent newly calculated 
    // medians from contaminating the calculations of subsequent pixels.
    Image result(width, height, channels);
    const unsigned char* src = image.data();
    unsigned char* dst = result.data();
    const int interiorXStart = offset;
    const int interiorXEnd = width - offset;
    const int interiorYStart = offset;
    const int interiorYEnd = height - offset;

    auto computeMedianAt = [&](int x, int y, int c, bool clampEdges) {
        std::array<int, 256> counts = {};

        for (int ky = -offset; ky <= offset; ++ky) {
            const int sampleY = clampEdges
                ? std::clamp(y + ky, 0, height - 1)
                : (y + ky);
            const int rowBase = sampleY * rowStride;

            for (int kx = -offset; kx <= offset; ++kx) {
                const int sampleX = clampEdges
                    ? std::clamp(x + kx, 0, width - 1)
                    : (x + kx);
                const int srcIndex = rowBase + sampleX * channels + c;
                ++counts[src[srcIndex]];
            }
        }

        return HistogramMedian::findMedianFromHistogram(counts, numElements);
    };

    for (int y = 0; y < height; ++y) {
        const bool isBorderRow = y < interiorYStart || y >= interiorYEnd;
        for (int x = 0; x < width; ++x) {
            if (isBorderRow || x < interiorXStart || x >= interiorXEnd) {
                const int dstBase = (y * width + x) * channels;
                for (int c = 0; c < channels; ++c) {
                    dst[dstBase + c] = computeMedianAt(x, y, c, true);
                }
            }
        }
    }

    // Handle the interior separately so the hot path does not pay for
    // clamping on every kernel tap.
    for (int y = interiorYStart; y < interiorYEnd; ++y) {
        for (int x = interiorXStart; x < interiorXEnd; ++x) {
            const int dstBase = (y * width + x) * channels;
            for (int c = 0; c < channels; ++c) {
                dst[dstBase + c] = computeMedianAt(x, y, c, false);
            }
        }
    }

    // Move the processed data back into the original image
    image = std::move(result);
}
