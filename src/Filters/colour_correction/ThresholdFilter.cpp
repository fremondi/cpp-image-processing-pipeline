// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/Filter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Image/Image.h"
#include <algorithm>

// Constructor implementation
ThresholdFilter::ThresholdFilter(int threshold, const std::string& colourspace) 
    : threshold_(threshold), colourspace_(colourspace) {}

// apply() implementation
void ThresholdFilter::apply(Image& image) {
    unsigned char* pixels = image.data();
    const int channels = image.channels();
    const int pixelCount = image.width() * image.height();

    if (channels == 1) {
        for (int pixelIndex = 0; pixelIndex < pixelCount; ++pixelIndex) {
            const unsigned char value = pixels[pixelIndex];
            pixels[pixelIndex] = (value >= threshold_) ? 255 : 0;
        }
        return;
    }

    if (channels >= 3) {
        const bool useHsv = (colourspace_ == "HSV");

        for (int pixelIndex = 0; pixelIndex < pixelCount; ++pixelIndex) {
            const int base = pixelIndex * channels;
            const unsigned char r = pixels[base];
            const unsigned char g = pixels[base + 1];
            const unsigned char b = pixels[base + 2];

            const unsigned char maxValue = std::max(r, std::max(g, b));
            const unsigned char minValue = std::min(r, std::min(g, b));
            const int intensity = useHsv
                ? static_cast<int>(maxValue)
                : (static_cast<int>(maxValue) + static_cast<int>(minValue)) / 2;

            const unsigned char outValue = (intensity >= threshold_) ? 255 : 0;
            pixels[base] = outValue;
            pixels[base + 1] = outValue;
            pixels[base + 2] = outValue;
        }
    }
}
