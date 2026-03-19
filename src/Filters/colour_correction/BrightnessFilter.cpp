// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/colour_correction/BrightnessFilter.h"
#include "Image/Image.h"
#include "Utils/Simd.h"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace {

/*
    Clamp an intermediate brightness result into the valid byte range.
*/
unsigned char clampToByte(int value)
{
    return static_cast<unsigned char>(std::clamp(value, 0, 255));
}

/*
    Compute the channel offset needed to move the current global average
    brightness to the target value used by the automatic mode.
*/
int computeAutoOffset(const Image& image)
{
    constexpr int targetAverage = 128;

    if (image.empty()) {
        return 0;
    }

    long long total = 0;
    for (std::size_t index = 0; index < image.size(); ++index) {
        total += image.data()[index];
    }

    const double currentAverage =
        static_cast<double>(total) / static_cast<double>(image.size());

    return static_cast<int>(targetAverage - currentAverage);
}

} // namespace

BrightnessFilter::BrightnessFilter(int offset)
    : offset_(offset), autoMode_(false)
{
    if (offset < -255 || offset > 255) {
        throw std::invalid_argument(
            "BrightnessFilter offset must be between -255 and 255.");
    }
}

BrightnessFilter::BrightnessFilter()
    : offset_(0), autoMode_(true)
{
}

void BrightnessFilter::apply(Image& image)
{
    const int brightnessOffset = autoMode_ ? computeAutoOffset(image) : offset_;

    unsigned char* pixels = image.data();
    const std::size_t pixelCount = image.size();

    AP_OMP_SIMD
    for (std::size_t index = 0; index < pixelCount; ++index) {
        const int adjustedValue = static_cast<int>(pixels[index]) + brightnessOffset;
        pixels[index] = clampToByte(adjustedValue);
    }
}
