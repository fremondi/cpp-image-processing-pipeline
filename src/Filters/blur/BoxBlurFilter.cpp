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

    const int numElements = kernelSize * kernelSize;
    const float weight = 1.0f / static_cast<float>(numElements);
    flatKernel_.assign(static_cast<std::size_t>(numElements), weight);
}

void BoxBlurFilter::apply(Image& image) {
    // The box kernel is uniform and depends only on kernel size, so cache the
    // flattened weights in the filter object and reuse them across apply() calls.
    Convolution::applyFlat(image, flatKernel_, kernelSize());
}
