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
#include <vector>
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

    // We must write the output to a temporary image to prevent newly calculated 
    // medians from contaminating the calculations of subsequent pixels.
    Image result(width, height, channels);

    // Pre-allocate the vector to avoid re-allocating memory in every inner loop
    std::vector<unsigned char> window;
    window.reserve(numElements);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                
                window.clear();

                // Collect all pixel intensities within the kSize * kSize neighborhood
                for (int ky = -offset; ky <= offset; ++ky) {
                    for (int kx = -offset; kx <= offset; ++kx) {
                        // getExtended handles the required edge extension policy safely
                        window.push_back(image.getExtended(x + kx, y + ky, c));
                    }
                }

                // HistogramMedian is optimized for the 8-bit pixel data used here.
                unsigned char medianValue = HistogramMedian::findMedian(window);
                
                result.at(x, y, c) = medianValue;
            }
        }
    }

    // Move the processed data back into the original image
    image = std::move(result);
}
