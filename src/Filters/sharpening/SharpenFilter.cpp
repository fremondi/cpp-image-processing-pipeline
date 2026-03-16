#include "SharpenFilter.h"
#include "../../utils/Kernel.h"
#include "../../utils/Convolution.h"

#include <algorithm>

void SharpenFilter::apply(Image& image)
{
    if (image.empty()) {
        return;
    }

    // Preserve original image
    Image original = image;

    // Get Laplacian kernel
    auto kernel = Kernel::laplacian();

    // Apply convolution (image now contains edge response)
    Convolution::apply(image, kernel);

    // Combine original image with edge response
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            for (int c = 0; c < image.channels(); ++c) {

                int value =
                    static_cast<int>(original.at(x,y,c)) +
                    static_cast<int>(image.at(x,y,c));

                value = std::clamp(value, 0, 255);

                image.at(x,y,c) =
                    static_cast<unsigned char>(value);
            }
        }
    }
}

std::string SharpenFilter::name() const
{
    return "sharpen";
}