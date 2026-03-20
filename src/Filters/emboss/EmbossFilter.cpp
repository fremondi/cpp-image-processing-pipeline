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
    const bool useHSL = (colourspace_ == "HSL");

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
        const unsigned char* src = image.data();
        unsigned char* intensityPixels = intensity.data();
        unsigned char* dst = image.data();

        std::vector<float> H(static_cast<std::size_t>(width) * height);
        std::vector<float> S(static_cast<std::size_t>(width) * height);

        // The RGB/HSL conversion walks contiguous buffers, so direct pointers
        // avoid repeated coordinate validation in both outer image passes.
        for (int idx = 0; idx < width * height; ++idx)
        {
            const int base = idx * channels;
            const unsigned char r = src[base];
            const unsigned char g = src[base + 1];
            const unsigned char b = src[base + 2];

            float h = 0.0f;
            float s = 0.0f;
            float val = 0.0f;

            if (useHSL) {
                    HSV::RGBtoHSL(r, g, b, h, s, val);
            } else { // default HSV
                HSV::RGBtoHSV(r, g, b, h, s, val);
            }

            H[idx] = h;
            S[idx] = s;
            intensityPixels[idx] = static_cast<unsigned char>(val * 255.0f);
        }

        // ---- Apply emboss on intensity ----
        Convolution::apply(intensity, kernel, strength_, 128.0f);

        // ---- Convert back ----
        const unsigned char* embossedIntensity = intensity.data();
        for (int idx = 0; idx < width * height; ++idx)
        {
            const float h = H[idx];
            const float s = S[idx];
            const float val = embossedIntensity[idx] / 255.0f;
            const int base = idx * channels;

            unsigned char r = 0;
            unsigned char g = 0;
            unsigned char b = 0;

            if (useHSL) {
                HSV::HSLtoRGB(h, s, val, r, g, b);
            } else {
                HSV::HSVtoRGB(h, s, val, r, g, b);
            }

            dst[base] = r;
            dst[base + 1] = g;
            dst[base + 2] = b;
        }

        return;
    }

    throw std::invalid_argument(
        "Emboss filter supports greyscale or HSV/HSL RGB/RGBA images only."
    );
}
