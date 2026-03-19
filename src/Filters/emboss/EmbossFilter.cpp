// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "EmbossFilter.h"

#include "../../Utils/Kernel.h"
#include "../../Utils/HSV_HSL.h"
#include "../../Utils/Convolution.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

/**
 * @brief Construct an EmbossFilter with given parameters.
 */
EmbossFilter::EmbossFilter(float strength,
                           const std::string& direction,
                           const std::string& colourspace)
{
    strength_ = strength;
    direction_ = direction;
    colourspace_ = colourspace;
}


/**
 * @brief Apply emboss effect to the image (in-place).
 *
 * Supports:
 * - Greyscale images (direct convolution with offset)
 * - RGB/RGBA images using HSV (V channel only)
 *
 * Throws if parameters or input format are invalid.
 */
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
        Convolution::apply(image, kernel, strength_, 128.0f);
        return;
    }

    // ===============================
    // RGB / RGBA IMAGE (HSV or HSL)
    // ===============================
    if (channels == 3 || channels == 4)
    {
        Image intensity(width, height, 1);

        std::vector<float> H(width * height);
        std::vector<float> S(width * height);

        // ---- Extract channel (V or L) ----
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                unsigned char r = image.at(x, y, 0);
                unsigned char g = image.at(x, y, 1);
                unsigned char b = image.at(x, y, 2);

                float h, s, val;
                int idx = y * width + x;

                if (colourspace_ == "HSL") {
                    HSV::RGBtoHSL(r, g, b, h, s, val);
                } else { // default HSV
                    HSV::RGBtoHSV(r, g, b, h, s, val);
                }

                H[idx] = h;
                S[idx] = s;

                intensity.at(x, y, 0) =
                    static_cast<unsigned char>(val * 255);
            }
        }

        // ---- Apply emboss on intensity ----
        Convolution::apply(intensity, kernel, strength_, 128.0f);

        // ---- Convert back ----
        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                int idx = y * width + x;

                float h = H[idx];
                float s = S[idx];
                float val = intensity.at(x, y, 0) / 255.0f;

                unsigned char r, g, b;

                if (colourspace_ == "HSL") {
                    HSV::HSLtoRGB(h, s, val, r, g, b);
                } else {
                    HSV::HSVtoRGB(h, s, val, r, g, b);
                }

                image.at(x, y, 0) = r;
                image.at(x, y, 1) = g;
                image.at(x, y, 2) = b;
            }
        }

        return;
    }

    throw std::invalid_argument(
        "Emboss filter supports greyscale or HSV/HSL RGB/RGBA images only."
    );
}