// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Image/Image.h"

#include <algorithm>
#include <stdexcept>

/*
    Convert an RGB image to greyscale using the luminance formula:

        grey = 0.2126R + 0.7152G + 0.0722B

    The output image stores a single greyscale channel.
*/
unsigned char GreyscaleFilter::luminanceAt(const Image& image, int x, int y)
{
    if (image.channels() == 1) {
        return image.at(x, y, 0);
    }

    if (image.channels() >= 3) {
        const float greyValue =
            0.2126f * image.at(x, y, 0) +
            0.7152f * image.at(x, y, 1) +
            0.0722f * image.at(x, y, 2);

        return static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));
    }

    // Fall back to the first channel for uncommon greyscale+alpha style inputs.
    return image.at(x, y, 0);
}

void GreyscaleFilter::apply(Image& image)
{
    // If the image is already greyscale, nothing needs to be done.
    if (image.channels() == 1) {
        return;
    }

    // Greyscale conversion requires at least 3 channels.
    if (image.channels() < 3) {
        throw std::runtime_error("GreyscaleFilter requires at least 3 channels.");
    }

    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const unsigned char* src = image.data();

    Image result(width, height, 1);
    unsigned char* dst = result.data();

    // Walk the interleaved source buffer linearly to avoid repeated bounds
    // checks and index recomputation in the hot loop.
    for (int pixelIndex = 0; pixelIndex < width * height; ++pixelIndex) {
        const int base = pixelIndex * channels;
        const float greyValue =
            0.2126f * src[base] +
            0.7152f * src[base + 1] +
            0.0722f * src[base + 2];
        dst[pixelIndex] = static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));
    }

    image = std::move(result);
}
