#include "Utils/Convolution.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

void Convolution::apply(
    Image& image,
    const std::vector<std::vector<float>>& kernel,
    float scale,
    float bias
) {
    if (image.empty()) {
        return;
    }

    int kHeight = kernel.size();

    if (kHeight == 0) {
        throw std::invalid_argument("Convolution: Kernel cannot be empty.");
    }

    int kWidth = kernel[0].size();

    if (kHeight != kWidth) {
        throw std::invalid_argument("Convolution: Kernel must be square.");
    }

    if (kHeight % 2 == 0) {
        throw std::invalid_argument("Convolution: Kernel size must be odd.");
    }

    const int offset = kHeight / 2;

    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const int rowStride = width * channels;

    // Flatten the kernel once so the hot loop reads contiguous weights.
    std::vector<float> flatKernel;
    flatKernel.reserve(static_cast<std::size_t>(kHeight) * kWidth);
    for (const auto& row : kernel) {
        if (static_cast<int>(row.size()) != kWidth) {
            throw std::invalid_argument("Convolution: Kernel rows must have equal width.");
        }
        flatKernel.insert(flatKernel.end(), row.begin(), row.end());
    }

    // Write results to a temporary image to avoid read/write conflicts
    Image result(width, height, channels);
    const unsigned char* src = image.data();
    unsigned char* dst = result.data();
    const int interiorXStart = offset;
    const int interiorXEnd = width - offset;
    const int interiorYStart = offset;
    const int interiorYEnd = height - offset;

    auto convolveAt = [&](int x, int y, bool clampEdges) {
        const int dstBase = (y * width + x) * channels;

        for (int c = 0; c < channels; ++c) {

            float sum = 0.0f;

            for (int ky = -offset; ky <= offset; ++ky) {
                const int sampleY = clampEdges
                    ? std::clamp(y + ky, 0, height - 1)
                    : (y + ky);
                const int kernelRow = (ky + offset) * kWidth;
                const int srcRowBase = sampleY * rowStride;

                for (int kx = -offset; kx <= offset; ++kx) {
                    const int sampleX = clampEdges
                        ? std::clamp(x + kx, 0, width - 1)
                        : (x + kx);
                    const int srcIndex = srcRowBase + sampleX * channels + c;
                    const float weight = flatKernel[kernelRow + (kx + offset)];
                    sum += static_cast<float>(src[srcIndex]) * weight;
                }
            }

            sum = scale * sum + bias;

            const int value = std::clamp(
                static_cast<int>(std::round(sum)),
                0,
                255
            );

            dst[dstBase + c] = static_cast<unsigned char>(value);
        }
    };

    for (int y = 0; y < height; ++y) {
        const bool isBorderRow = y < interiorYStart || y >= interiorYEnd;
        for (int x = 0; x < width; ++x) {
            if (isBorderRow || x < interiorXStart || x >= interiorXEnd) {
                convolveAt(x, y, true);
            }
        }
    }

    for (int y = interiorYStart; y < interiorYEnd; ++y) {
        for (int x = interiorXStart; x < interiorXEnd; ++x) {
            convolveAt(x, y, false);
        }
    }

    // Move result back into original image
    image = std::move(result);
}
