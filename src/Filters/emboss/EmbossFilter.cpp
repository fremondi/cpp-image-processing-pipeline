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
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

void applyGreyscaleEmboss(
    Image& image,
    const std::vector<std::vector<float>>& kernel,
    float strength
)
{
    const int width = image.width();
    const int height = image.height();
    const unsigned char* src = image.data();
    Image result(width, height, 1);
    unsigned char* dst = result.data();

    const float k00 = kernel[0][0];
    const float k01 = kernel[0][1];
    const float k02 = kernel[0][2];
    const float k10 = kernel[1][0];
    const float k11 = kernel[1][1];
    const float k12 = kernel[1][2];
    const float k20 = kernel[2][0];
    const float k21 = kernel[2][1];
    const float k22 = kernel[2][2];

    for (int y = 0; y < height; ++y) {
        const int northY = std::max(y - 1, 0);
        const int southY = std::min(y + 1, height - 1);
        const int northBase = northY * width;
        const int rowBase = y * width;
        const int southBase = southY * width;

        for (int x = 0; x < width; ++x) {
            const int westX = std::max(x - 1, 0);
            const int eastX = std::min(x + 1, width - 1);

            const float sum =
                (src[northBase + westX] * k00) +
                (src[northBase + x] * k01) +
                (src[northBase + eastX] * k02) +
                (src[rowBase + westX] * k10) +
                (src[rowBase + x] * k11) +
                (src[rowBase + eastX] * k12) +
                (src[southBase + westX] * k20) +
                (src[southBase + x] * k21) +
                (src[southBase + eastX] * k22);

            // Preserve the original emboss formula exactly:
            // output = clamp(round(strength * response + 128), 0, 255).
            const int value = std::clamp(
                static_cast<int>(std::round((strength * sum) + 128.0f)),
                0,
                255
            );

            dst[rowBase + x] = static_cast<unsigned char>(value);
        }
    }

    image = std::move(result);
}

} // namespace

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
        applyGreyscaleEmboss(image, kernel, strength_);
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
