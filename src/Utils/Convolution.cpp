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

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {

            for (int c = 0; c < channels; ++c) {

                float sum = 0.0f;

                // Apply convolution kernel
                for (int ky = -offset; ky <= offset; ++ky) {
                    for (int kx = -offset; kx <= offset; ++kx) {

                        float pixelValue =
                            static_cast<float>(image.getExtended(x + kx, y + ky, c));

                        float weight =
                            flatKernel[(ky + offset) * kWidth + (kx + offset)];

                        sum += pixelValue * weight;
                    }
                }

                // Apply scale and bias (important for emboss)
                sum = scale * sum + bias;

                int value = static_cast<int>(std::round(sum));

                value = std::clamp(value, 0, 255);

                result.at(x, y, c) =
                    static_cast<unsigned char>(value);
            }
        }
    }

    // Move result back into original image
    image = std::move(result);
}
