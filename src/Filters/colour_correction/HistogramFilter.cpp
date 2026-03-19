// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/colour_correction/HistogramFilter.h"
#include "Image/Image.h"
#include "Utils/HSV_HSL.h"

#include <array>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

/**
 * @brief Computes the frequency histogram of an array of intensity values.
 * @return A vector of size 256 containing the counts of each intensity [0-255].
 */
std::array<int, 256> computeHistogram(const unsigned char* values, std::size_t count)
{
    std::array<int, 256> hist = {};
    for (std::size_t index = 0; index < count; ++index) {
        const unsigned char value = values[index];
        hist[value]++;
    }
    return hist;
}

/**
 * @brief Computes the Cumulative Distribution Function (CDF) from a histogram.
 */
std::array<int, 256> computeCDF(const std::array<int, 256>& hist)
{
    std::array<int, 256> cdf = {};
    cdf[0] = hist[0];

    for (int i = 1; i < 256; i++) {
        cdf[i] = cdf[i - 1] + hist[i];
    }

    return cdf;
}

/**
 * @brief Builds a look-up table (LUT) mapping old intensities to new equalised intensities.
 */
std::array<unsigned char, 256> buildEqualisationMap(const std::array<int, 256>& cdf, int totalPixels)
{
    if (totalPixels <= 0) {
        throw std::runtime_error("buildEqualisationMap: totalPixels must be positive");
    }

    std::array<unsigned char, 256> mapping = {};

    int cdfMin = 0;
    bool found = false;

    // Find the first non-zero CDF value
    for (int i = 0; i < 256; i++) {
        if (cdf[i] != 0) {
            cdfMin = cdf[i];
            found = true;
            break;
        }
    }

    if (!found) {
        return mapping;
    }

    // FIX: If the image has a constant intensity (monochrome), return an identity mapping.
    // This prevents the entire image from turning black after equalisation.
    if (totalPixels == cdfMin) {
        for (int i = 0; i < 256; i++) {
            mapping[i] = static_cast<unsigned char>(i);
        }
        return mapping;
    }

    // Calculate the equalised mapping
    for (int i = 0; i < 256; i++) {
        float normalized = static_cast<float>(cdf[i] - cdfMin) /
                           static_cast<float>(totalPixels - cdfMin);

        // Clamp the normalized value just in case
        if (normalized < 0.0f) normalized = 0.0f;
        if (normalized > 1.0f) normalized = 1.0f;

        // Use std::round to avoid truncation bias
        int mappedValue = static_cast<int>(std::round(normalized * 255.0f));
        mapping[i] = static_cast<unsigned char>(std::clamp(mappedValue, 0, 255));
    }

    return mapping;
}

/**
 * @brief Applies histogram equalisation to a single-channel greyscale image.
 */
void equaliseGreyscaleImage(Image& image)
{
    if (image.empty()) {
        throw std::runtime_error("equaliseGreyscaleImage: image is empty");
    }

    if (!image.isGreyscale()) {
        throw std::runtime_error("equaliseGreyscaleImage: image is not greyscale");
    }

    const int totalPixels = image.width() * image.height();
    unsigned char* pixels = image.data();

    const std::array<int, 256> hist = computeHistogram(pixels, image.size());
    const std::array<int, 256> cdf = computeCDF(hist);
    const std::array<unsigned char, 256> mapping = buildEqualisationMap(cdf, totalPixels);

    for (std::size_t index = 0; index < image.size(); ++index) {
        pixels[index] = mapping[pixels[index]];
    }
}

/**
 * @brief Applies histogram equalisation to an RGB image via HSV or HSL colourspace.
 */
void equaliseRGBImage(Image& image, const std::string& colourspace)
{
    if (image.empty()) {
        throw std::runtime_error("equaliseRGBImage: image is empty");
    }

    if (image.channels() < 3) {
        throw std::runtime_error("equaliseRGBImage: image is not RGB");
    }

    if (colourspace != "HSV" && colourspace != "HSL") {
        throw std::runtime_error("equaliseRGBImage: colourspace must be HSV or HSL");
    }

    const int width = image.width();
    const int height = image.height();
    const int totalPixels = width * height;
    const int channels = image.channels();
    unsigned char* pixels = image.data();

    std::vector<float> cachedHues(totalPixels, 0.0f);
    std::vector<float> cachedSaturations(totalPixels, 0.0f);
    std::vector<unsigned char> intensities(totalPixels, 0);
    std::array<int, 256> hist = {};

    // Cache H/S plus the equalised intensity input so we do not convert the
    // same pixel to HSV/HSL twice.
    for (int pixelIndex = 0; pixelIndex < totalPixels; ++pixelIndex) {
        const int base = pixelIndex * channels;
        const unsigned char r = pixels[base];
        const unsigned char g = pixels[base + 1];
        const unsigned char b = pixels[base + 2];

        if (colourspace == "HSV") {
            float h = 0.0f;
            float s = 0.0f;
            float v = 0.0f;
            HSV::RGBtoHSV(r, g, b, h, s, v);
            cachedHues[pixelIndex] = h;
            cachedSaturations[pixelIndex] = s;
            intensities[pixelIndex] = static_cast<unsigned char>(std::round(v * 255.0f));
        } else {
            float h = 0.0f;
            float s = 0.0f;
            float l = 0.0f;
            HSV::RGBtoHSL(r, g, b, h, s, l);
            cachedHues[pixelIndex] = h;
            cachedSaturations[pixelIndex] = s;
            intensities[pixelIndex] = static_cast<unsigned char>(std::round(l * 255.0f));
        }

        ++hist[intensities[pixelIndex]];
    }

    const std::array<int, 256> cdf = computeCDF(hist);
    const std::array<unsigned char, 256> mapping = buildEqualisationMap(cdf, totalPixels);

    for (int pixelIndex = 0; pixelIndex < totalPixels; ++pixelIndex) {
        const int base = pixelIndex * channels;
        unsigned char r = pixels[base];
        unsigned char g = pixels[base + 1];
        unsigned char b = pixels[base + 2];
        const float mappedIntensity = mapping[intensities[pixelIndex]] / 255.0f;

        if (colourspace == "HSV") {
            HSV::HSVtoRGB(
                cachedHues[pixelIndex],
                cachedSaturations[pixelIndex],
                mappedIntensity,
                r,
                g,
                b
            );
        } else {
            HSV::HSLtoRGB(
                cachedHues[pixelIndex],
                cachedSaturations[pixelIndex],
                mappedIntensity,
                r,
                g,
                b
            );
        }

        pixels[base] = r;
        pixels[base + 1] = g;
        pixels[base + 2] = b;
    }
}

} // namespace

// -----------------------------------------------------------------------------
// HistogramFilter Class Implementation
// -----------------------------------------------------------------------------

HistogramFilter::HistogramFilter(const std::string& colourspace)
    : colourspace_(colourspace)
{
}

void HistogramFilter::apply(Image& image)
{
    if (image.empty()) {
        throw std::runtime_error("HistogramFilter: image is empty");
    }

    if (image.isGreyscale()) {
        equaliseGreyscaleImage(image);
        return;
    }

    if (image.channels() >= 3) {
        equaliseRGBImage(image, colourspace_);
        return;
    }

    throw std::runtime_error("HistogramFilter: unsupported image format");
}

std::string HistogramFilter::name() const
{
    return "Histogram";
}
