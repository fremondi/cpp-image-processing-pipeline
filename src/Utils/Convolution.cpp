#include "src/Utils/Convolution.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

void Convolution::apply(Image& image, const std::vector<std::vector<float>>& kernel) {
    if (image.empty()) {
        return; // Nothing to do
    }

    int kHeight = kernel.size();
    if (kHeight == 0) {
        throw std::invalid_argument("Convolution: Kernel cannot be empty.");
    }

    int kWidth = kernel[0].size();
    if (kHeight != kWidth) {
        throw std::invalid_argument("Convolution: Kernel must be a square matrix.");
    }

    if (kHeight % 2 == 0) {
        throw std::invalid_argument("Convolution: Kernel dimensions must be odd.");
    }

    int offset = kHeight / 2;
    int width = image.width();
    int height = image.height();
    int channels = image.channels();

    // We must write the output to a temporary image.
    // If we modified the original image in-place during the loop, 
    // the convolution of subsequent pixels would read the newly blurred values 
    // instead of the original ones, causing a "smearing" glitch.
    Image result(width, height, channels);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                
                float sum = 0.0f;

                // Apply the kernel around the current pixel
                for (int ky = -offset; ky <= offset; ++ky) {
                    for (int kx = -offset; kx <= offset; ++kx) {
                        
                        // Image::getExtended safely handles out-of-bounds coordinates
                        float pixelValue = static_cast<float>(image.getExtended(x + kx, y + ky, c));
                        float weight = kernel[ky + offset][kx + offset];
                        
                        sum += pixelValue * weight;
                    }
                }

                // Standardize and clamp the result to valid RGB range [0, 255]
                // std::round is used to prevent continuous darkening across multiple passes
                int clampedValue = static_cast<int>(std::round(sum));
                clampedValue = std::clamp(clampedValue, 0, 255);

                result.at(x, y, c) = static_cast<unsigned char>(clampedValue);
            }
        }
    }

    // Move the processed data back into the original image object.
    // Since 'Image' relies on std::vector which safely handles std::move, 
    // this efficiently swaps the internal buffer without a deep copy.
    image = std::move(result);
}