#include "EmbossFilter.h"

#include "../../Utils/Kernel.h"
#include "../../Utils/HSV.h"
#include "../../Utils/Convolution.h"

#include <algorithm>
#include <stdexcept>
#include <vector>


EmbossFilter::EmbossFilter(float strength,
                           const std::string& direction,
                           const std::string& colourspace)
{
    strength_ = strength;
    direction_ = direction;
    colourspace_ = colourspace;
}


void EmbossFilter::apply(Image& image)
{
    if (image.empty())
        return;

    if (strength_ <= 0.0f)
        throw std::invalid_argument("Emboss strength must be positive.");

    std::vector<std::vector<float>> kernel;

    if (direction_ == "NW")
        kernel = Kernel::embossNW();
    else if (direction_ == "NE")
        kernel = Kernel::embossNE();
    else if (direction_ == "SE")
        kernel = Kernel::embossSE();
    else if (direction_ == "SW")
        kernel = Kernel::embossSW();
    else
        throw std::invalid_argument("Invalid emboss direction");

    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();


    // ===============================
    // GREYSCALE IMAGE
    // ===============================
    if (channels == 1)
    {
        // apply:  S * (G * I) + 128
        Convolution::apply(image, kernel, strength_, 128.0f);
        return;
    }


    // ===============================
    // RGB / RGBA IMAGE USING HSV
    // ===============================
    if ((channels == 3 || channels == 4) && colourspace_ == "HSV")
    {
        Image valueChannel(width, height, 1);

        std::vector<float> H(width * height);
        std::vector<float> S(width * height);

        // Extract HSV
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                unsigned char r = image.at(x, y, 0);
                unsigned char g = image.at(x, y, 1);
                unsigned char b = image.at(x, y, 2);

                float h, s, v;
                HSV::RGBtoHSV(r, g, b, h, s, v);

                int idx = y * width + x;

                H[idx] = h;
                S[idx] = s;

                valueChannel.at(x, y, 0) =
                    static_cast<unsigned char>(v * 255);
            }
        }

        // Apply emboss convolution to V channel
        Convolution::apply(valueChannel, kernel, strength_, 128.0f);

        // Convert back to RGB
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                int idx = y * width + x;

                float h = H[idx];
                float s = S[idx];
                float v = valueChannel.at(x, y, 0) / 255.0f;

                unsigned char r, g, b;
                HSV::HSVtoRGB(h, s, v, r, g, b);

                image.at(x, y, 0) = r;
                image.at(x, y, 1) = g;
                image.at(x, y, 2) = b;
                // alpha unchanged if channels == 4
            }
        }

        return;
    }

    throw std::invalid_argument(
        "Emboss filter supports greyscale or HSV-based RGB/RGBA images only."
    );
}