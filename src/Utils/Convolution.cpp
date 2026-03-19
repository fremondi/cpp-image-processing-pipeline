// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Utils/Convolution.h"
#include "Utils/Simd.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

void Convolution::applyFlat(
    Image& image,
    const std::vector<float>& flatKernel,
    int kernelSize,
    float scale,
    float bias
) {
    if (image.empty()) {
        return;
    }

    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("Convolution: Kernel size must be odd.");
    }
    if (static_cast<int>(flatKernel.size()) != kernelSize * kernelSize) {
        throw std::invalid_argument("Convolution: Flattened kernel size does not match kernel dimensions.");
    }

    const int offset = kernelSize / 2;

    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    // Number of bytes between the start of adjacent rows in the interleaved buffer.
    const int rowStride = width * channels;

    // Write into a separate image so every output pixel sees the original input.
    Image result(width, height, channels);
    const unsigned char* src = image.data();
    unsigned char* dst = result.data();
    // Pixels outside this rectangle need edge-extension logic.
    const int interiorXStart = offset;
    const int interiorXEnd = width - offset;
    const int interiorYStart = offset;
    const int interiorYEnd = height - offset;

    auto convolveAt = [&](int x, int y, bool clampEdges) {
        // Channels are interleaved, so one pixel occupies `channels` consecutive bytes.
        const int dstBase = (y * width + x) * channels;

        for (int c = 0; c < channels; ++c) {

            float sum = 0.0f;

            for (int ky = -offset; ky <= offset; ++ky) {
                // Border pixels preserve extend-padding by clamping each sample.
                const int sampleY = clampEdges
                    ? std::clamp(y + ky, 0, height - 1)
                    : (y + ky);
                const int kernelRow = (ky + offset) * kernelSize;
                const int srcRowBase = sampleY * rowStride;

                AP_OMP_SIMD_REDUCTION_PLUS(sum)
                for (int kernelX = 0; kernelX < kernelSize; ++kernelX) {
                    // Interior pixels skip clamping because every sample is known in-bounds.
                    const int kx = kernelX - offset;
                    const int sampleX = clampEdges
                        ? std::clamp(x + kx, 0, width - 1)
                        : (x + kx);
                    const int srcIndex = srcRowBase + sampleX * channels + c;
                    const float weight = flatKernel[kernelRow + kernelX];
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

    // Process the border first, where extend-padding is required.
    for (int y = 0; y < height; ++y) {
        const bool isBorderRow = y < interiorYStart || y >= interiorYEnd;
        for (int x = 0; x < width; ++x) {
            if (isBorderRow || x < interiorXStart || x >= interiorXEnd) {
                convolveAt(x, y, true);
            }
        }
    }

    // The interior region never touches the image edge, so it can use the fast path.
    for (int y = interiorYStart; y < interiorYEnd; ++y) {
        for (int x = interiorXStart; x < interiorXEnd; ++x) {
            convolveAt(x, y, false);
        }
    }

    // Move result back into original image
    image = std::move(result);
}

void Convolution::apply(
    Image& image,
    const std::vector<std::vector<float>>& kernel,
    float scale,
    float bias
) {
    const int kHeight = kernel.size();

    if (kHeight == 0) {
        throw std::invalid_argument("Convolution: Kernel cannot be empty.");
    }

    const int kWidth = kernel[0].size();

    if (kHeight != kWidth) {
        throw std::invalid_argument("Convolution: Kernel must be square.");
    }

    if (kHeight % 2 == 0) {
        throw std::invalid_argument("Convolution: Kernel size must be odd.");
    }

    // Flatten once here, then hand off to the shared hot path so callers with
    // cached kernels can bypass this setup work via applyFlat().
    std::vector<float> flatKernel;
    flatKernel.reserve(static_cast<std::size_t>(kHeight) * kWidth);
    for (const auto& row : kernel) {
        if (static_cast<int>(row.size()) != kWidth) {
            throw std::invalid_argument("Convolution: Kernel rows must have equal width.");
        }
        flatKernel.insert(flatKernel.end(), row.begin(), row.end());
    }

    applyFlat(image, flatKernel, kHeight, scale, bias);
}
