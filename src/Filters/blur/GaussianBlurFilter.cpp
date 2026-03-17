#include "Filters/blur/GaussianBlurFilter.h"
#include "Image/Image.h"
#include "Utils/Convolution.h"
#include <vector>
#include <cmath>
#include <stdexcept>

// Ensure pi is defined for the Gaussian formula
constexpr float PI = 3.14159265358979323846f;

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
    int kSize = kernelSize();
    std::vector<std::vector<float>> kernel(kSize, std::vector<float>(kSize, 0.0f));

    float sum = 0.0f;
    int offset = kSize / 2;
    
    // Pre-compute common terms for the Gaussian formula
    float twoSigmaSquared = 2.0f * stdev_ * stdev_;
    float normalizationPrefix = 1.0f / (PI * twoSigmaSquared);

    // 1. Generate the Gaussian weights
    for (int ky = -offset; ky <= offset; ++ky) {
        for (int kx = -offset; kx <= offset; ++kx) {
            
            // Calculate the distance squared from the center (0,0)
            float distanceSquared = static_cast<float>(kx * kx + ky * ky);
            
            // Apply the 2D Gaussian formula
            float weight = normalizationPrefix * std::exp(-distanceSquared / twoSigmaSquared);
            
            // Map the (-offset to offset) coordinates to array indices (0 to kSize-1)
            kernel[ky + offset][kx + offset] = weight;
            sum += weight;
        }
    }

    // 2. Normalize the kernel
    // The sum of all weights must equal exactly 1.0 to ensure the image 
    // doesn't artificially brighten or darken after the convolution.
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            kernel[y][x] /= sum;
        }
    }

    // 3. Delegate to the convolution engine
    Convolution::apply(image, kernel);
}