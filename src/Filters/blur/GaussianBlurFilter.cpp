// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/blur/GaussianBlurFilter.h"
#include "Image/Image.h"
#include "Utils/Simd.h"
#include <algorithm>
#include <vector>
#include <cmath>
#include <stdexcept>

// Ensure pi is defined for the Gaussian formula
constexpr float PI = 3.14159265358979323846f;

namespace {

int clampIndex(int value, int low, int high) {
    return std::max(low, std::min(value, high));
}

// A 2D Gaussian is separable, so a normalized 1D kernel can be reused for
// both passes instead of materializing a full k x k matrix.
std::vector<float> buildKernel1D(int kernelSize, float stdev) {
    const int radius = kernelSize / 2;
    const float twoSigmaSquared = 2.0f * stdev * stdev;

    std::vector<float> kernel(kernelSize, 0.0f);
    float sum = 0.0f;

    for (int i = -radius; i <= radius; ++i) {
        const float distanceSquared = static_cast<float>(i * i);
        const float weight =
            (1.0f / std::sqrt(PI * twoSigmaSquared)) *
            std::exp(-distanceSquared / twoSigmaSquared);
        kernel[i + radius] = weight;
        sum += weight;
    }

    for (float& value : kernel) {
        value /= sum;
    }

    return kernel;
}

} // namespace

GaussianBlurFilter::GaussianBlurFilter(int kernelSize, float stdev) 
    : BlurFilter(kernelSize), stdev_(stdev) {
    
    // Validate kernel size (must be positive odd)
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("GaussianBlurFilter: Kernel size must be a positive odd integer.");
    }

    // Validate standard deviation
    if (stdev <= 0.0f) {
        throw std::invalid_argument("GaussianBlurFilter: Standard deviation must be strictly positive.");
    }
}

void GaussianBlurFilter::apply(Image& image) {
    if (image.empty()) {
        return;
    }

    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const int rowStride = width * channels;
    const int radius = kernelSize() / 2;
    const std::vector<float> kernel = buildKernel1D(kernelSize(), stdev_);

    const unsigned char* src = image.data();
    // Keep the horizontal pass in floating point so we round only once after
    // the final vertical pass, matching the full 2D convolution more closely.
    std::vector<float> horizontalPass(
        static_cast<std::size_t>(width) * height * channels,
        0.0f
    );

    for (int y = 0; y < height; ++y) {
        const int rowBase = y * rowStride;

        for (int x = 0; x < width; ++x) {
            const int pixelBase = rowBase + x * channels;

            for (int c = 0; c < channels; ++c) {
                float sum = 0.0f;

                AP_OMP_SIMD_REDUCTION_PLUS(sum)
                for (int kernelIndex = 0; kernelIndex < kernelSize(); ++kernelIndex) {
                    const int dx = kernelIndex - radius;
                    const int sampleX = clampIndex(x + dx, 0, width - 1);
                    const int srcIndex = rowBase + sampleX * channels + c;
                    sum += static_cast<float>(src[srcIndex]) * kernel[kernelIndex];
                }

                horizontalPass[static_cast<std::size_t>(pixelBase + c)] = sum;
            }
        }
    }

    unsigned char* dst = image.data();

    // The second 1D pass completes the separable blur and writes the final
    // clamped image values back into the original image buffer.
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int pixelBase = (y * width + x) * channels;

            for (int c = 0; c < channels; ++c) {
                float sum = 0.0f;

                AP_OMP_SIMD_REDUCTION_PLUS(sum)
                for (int kernelIndex = 0; kernelIndex < kernelSize(); ++kernelIndex) {
                    const int dy = kernelIndex - radius;
                    const int sampleY = clampIndex(y + dy, 0, height - 1);
                    const int sampleIndex = (sampleY * width + x) * channels + c;
                    sum += horizontalPass[static_cast<std::size_t>(sampleIndex)] * kernel[kernelIndex];
                }

                const int value = std::clamp(
                    static_cast<int>(std::round(sum)),
                    0,
                    255
                );
                dst[pixelBase + c] = static_cast<unsigned char>(value);
            }
        }
    }
}
