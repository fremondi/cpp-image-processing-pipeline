#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Image/Image.h"

#include <algorithm>
#include <stdexcept>

/*
    Convert an RGB image to greyscale using the luminance formula:

        grey = 0.2126R + 0.7152G + 0.0722B

    The resulting grey value replaces R, G, and B so that the
    image remains a 3-channel image.
*/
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

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {

            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            float greyValue =
                0.2126f * r +
                0.7152f * g +
                0.0722f * b;

            unsigned char grey =
                static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));

            image.at(x, y, 0) = grey;
            image.at(x, y, 1) = grey;
            image.at(x, y, 2) = grey;
        }
    }
}