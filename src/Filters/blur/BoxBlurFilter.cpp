// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/blur/BoxBlurFilter.h"
#include "Image/Image.h"
#include "Utils/Convolution.h"
#include <vector>
#include <stdexcept>

BoxBlurFilter::BoxBlurFilter(int kernelSize) : BlurFilter(kernelSize) {
    // Enforce constraint: kernel size must be a positive odd integer (e.g., 3, 5, 7).
    // An odd kernel size ensures there is a well-defined center pixel for the convolution operation.
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("BoxBlurFilter: Kernel size must be a positive odd integer.");
    }
}

void BoxBlurFilter::apply(Image& image) {
    int kSize = kernelSize();
    int numElements = kSize * kSize;
    
    // Calculate the uniform weight for the box blur.
    float weight = 1.0f / static_cast<float>(numElements);

    // Dynamically construct the 2D convolution kernel.
    // For example, if kSize = 3, this creates a 3x3 matrix where every element is 1/9.
    std::vector<std::vector<float>> kernel(kSize, std::vector<float>(kSize, weight));

    // Delegate the actual mathematical convolution to the utility function.
    // The required "extend" edge handling logic will be implemented inside Convolution::apply.
    Convolution::apply(image, kernel);
}