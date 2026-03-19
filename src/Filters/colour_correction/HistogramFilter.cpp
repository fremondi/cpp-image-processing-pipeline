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

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

/**
 * @brief Computes the frequency histogram of an array of intensity values.
 * @return A vector of size 256 containing the counts of each intensity [0-255].
 */
std::vector<int> computeHistogram(const std::vector<unsigned char>& values)
{
    std::vector<int> hist(256, 0);
    for (unsigned char value : values) {
        hist[value]++;
    }
    return hist;
}

/**
 * @brief Computes the Cumulative Distribution Function (CDF) from a histogram.
 */
std::vector<int> computeCDF(const std::vector<int>& hist)
{
    if (hist.size() != 256) {
        throw std::runtime_error("computeCDF: histogram size must be 256");
    }

    std::vector<int> cdf(256, 0);
    cdf[0] = hist[0];

    for (int i = 1; i < 256; i++) {
        cdf[i] = cdf[i - 1] + hist[i];
    }

    return cdf;
}

/**
 * @brief Builds a look-up table (LUT) mapping old intensities to new equalised intensities.
 */
std::vector<unsigned char> buildEqualisationMap(const std::vector<int>& cdf, int totalPixels)
{
    if (cdf.size() != 256) {
        throw std::runtime_error("buildEqualisationMap: CDF size must be 256");
    }

    if (totalPixels <= 0) {
        throw std::runtime_error("buildEqualisationMap: totalPixels must be positive");
    }

    std::vector<unsigned char> mapping(256, 0);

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

    int width = image.width();
    int height = image.height();
    int totalPixels = width * height;

    std::vector<unsigned char> values;
    values.reserve(totalPixels);

    // Extract intensity values
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            values.push_back(image.at(x, y, 0));
        }
    }

    // Compute histogram, CDF, and generate the LUT
    std::vector<int> hist = computeHistogram(values);
    std::vector<int> cdf = computeCDF(hist);
    std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    // Apply the mapping back to the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char& pixel = image.at(x, y, 0);
            pixel = mapping[pixel];
        }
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

    int width = image.width();
    int height = image.height();
    int totalPixels = width * height;

    std::vector<unsigned char> values;
    values.reserve(totalPixels);

    // Pass 1: Convert RGB to requested colourspace and extract the intensity channel (V or L)
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            unsigned char value = 0;

            if (colourspace == "HSV") {
                float h, s, v;
                HSV::RGBtoHSV(r, g, b, h, s, v);
                value = static_cast<unsigned char>(std::round(v * 255.0f));
            } else {
                float h, s, l;
                HSV::RGBtoHSL(r, g, b, h, s, l);
                value = static_cast<unsigned char>(std::round(l * 255.0f));
            }

            values.push_back(value);
        }
    }

    // Compute histogram, CDF, and generate the LUT based on the intensity channel
    std::vector<int> hist = computeHistogram(values);
    std::vector<int> cdf = computeCDF(hist);
    std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    // Pass 2: Apply the equalised mapping and convert back to RGB
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            if (colourspace == "HSV") {
                float h, s, v;
                HSV::RGBtoHSV(r, g, b, h, s, v);

                unsigned char oldValue = static_cast<unsigned char>(std::round(v * 255.0f));
                unsigned char newValue = mapping[oldValue];
                float newV = newValue / 255.0f;

                HSV::HSVtoRGB(h, s, newV, r, g, b);
            } else {
                float h, s, l;
                HSV::RGBtoHSL(r, g, b, h, s, l);

                unsigned char oldValue = static_cast<unsigned char>(std::round(l * 255.0f));
                unsigned char newValue = mapping[oldValue];
                float newL = newValue / 255.0f;

                HSV::HSLtoRGB(h, s, newL, r, g, b);
            }

            image.at(x, y, 0) = r;
            image.at(x, y, 1) = g;
            image.at(x, y, 2) = b;
        }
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