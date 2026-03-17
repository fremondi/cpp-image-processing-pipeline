#include "Filters/colour_correction/HistogramFilter.h"
#include "Image/Image.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

/**
 * @brief Converts RGB values to HSV (Hue, Saturation, Value)
 * @param r, g, b Input RGB values in [0, 255]
 * @param h, s, v Output Hue in [0, 360), Saturation and Value in [0.0, 1.0]
 */
void rgbToHSV(
    unsigned char r,
    unsigned char g,
    unsigned char b,
    float& h,
    float& s,
    float& v
)
{
    float rf = r / 255.0f;
    float gf = g / 255.0f;
    float bf = b / 255.0f;

    float maxVal = std::max({rf, gf, bf});
    float minVal = std::min({rf, gf, bf});
    float delta  = maxVal - minVal;

    v = maxVal; // Value is the maximum of R, G, B

    // Calculate Saturation
    if (maxVal == 0.0f) {
        s = 0.0f;
    } else {
        s = delta / maxVal;
    }

    // Calculate Hue
    if (delta == 0.0f) {
        h = 0.0f; // Grayscale image, hue is technically undefined, set to 0
    } else if (maxVal == rf) {
        h = 60.0f * std::fmod(((gf - bf) / delta), 6.0f);
    } else if (maxVal == gf) {
        h = 60.0f * (((bf - rf) / delta) + 2.0f);
    } else {
        h = 60.0f * (((rf - gf) / delta) + 4.0f);
    }

    // Ensure Hue is positive
    if (h < 0.0f) {
        h += 360.0f;
    }
}

/**
 * @brief Converts HSV (Hue, Saturation, Value) back to RGB
 * @param h, s, v Input Hue in [0, 360), Saturation and Value in [0.0, 1.0]
 * @param r, g, b Output RGB values in [0, 255]
 */
void hsvToRGB(
    float h,
    float s,
    float v,
    unsigned char& r,
    unsigned char& g,
    unsigned char& b
)
{
    float c = v * s; // Chroma
    float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = v - c; // Match value

    float rf, gf, bf;

    if (h < 60.0f) {
        rf = c; gf = x; bf = 0.0f;
    } else if (h < 120.0f) {
        rf = x; gf = c; bf = 0.0f;
    } else if (h < 180.0f) {
        rf = 0.0f; gf = c; bf = x;
    } else if (h < 240.0f) {
        rf = 0.0f; gf = x; bf = c;
    } else if (h < 300.0f) {
        rf = x; gf = 0.0f; bf = c;
    } else {
        rf = c; gf = 0.0f; bf = x;
    }

    // Use std::round to avoid truncation bias, and std::clamp to prevent edge overflow
    r = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((rf + m) * 255.0f)), 0, 255));
    g = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((gf + m) * 255.0f)), 0, 255));
    b = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((bf + m) * 255.0f)), 0, 255));
}

/**
 * @brief Converts RGB values to HSL (Hue, Saturation, Lightness)
 * @param r, g, b Input RGB values in [0, 255]
 * @param h, s, l Output Hue in [0, 360), Saturation and Lightness in [0.0, 1.0]
 */
void rgbToHSL(
    unsigned char r,
    unsigned char g,
    unsigned char b,
    float& h,
    float& s,
    float& l
)
{
    float rf = r / 255.0f;
    float gf = g / 255.0f;
    float bf = b / 255.0f;

    float maxVal = std::max({rf, gf, bf});
    float minVal = std::min({rf, gf, bf});
    float delta = maxVal - minVal;

    l = (maxVal + minVal) / 2.0f; // Lightness is the average of max and min

    // Calculate Hue and Saturation
    if (delta == 0.0f) {
        h = 0.0f;
        s = 0.0f;
        return;
    }

    float denom = 1.0f - std::fabs(2.0f * l - 1.0f);
    if (denom == 0.0f) {
        s = 0.0f;
    } else {
        s = delta / denom;
    }

    if (maxVal == rf) {
        h = 60.0f * std::fmod(((gf - bf) / delta), 6.0f);
    } else if (maxVal == gf) {
        h = 60.0f * (((bf - rf) / delta) + 2.0f);
    } else {
        h = 60.0f * (((rf - gf) / delta) + 4.0f);
    }

    if (h < 0.0f) {
        h += 360.0f;
    }
}

/**
 * @brief Converts HSL (Hue, Saturation, Lightness) back to RGB
 * @param h, s, l Input Hue in [0, 360), Saturation and Lightness in [0.0, 1.0]
 * @param r, g, b Output RGB values in [0, 255]
 */
void hslToRGB(
    float h,
    float s,
    float l,
    unsigned char& r,
    unsigned char& g,
    unsigned char& b
)
{
    float c = (1.0f - std::fabs(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c / 2.0f; // Match lightness

    float rf, gf, bf;

    if (h < 60.0f) {
        rf = c; gf = x; bf = 0.0f;
    } else if (h < 120.0f) {
        rf = x; gf = c; bf = 0.0f;
    } else if (h < 180.0f) {
        rf = 0.0f; gf = c; bf = x;
    } else if (h < 240.0f) {
        rf = 0.0f; gf = x; bf = c;
    } else if (h < 300.0f) {
        rf = x; gf = 0.0f; bf = c;
    } else {
        rf = c; gf = 0.0f; bf = x;
    }

    // Use std::round to avoid truncation bias, and std::clamp to prevent edge overflow
    r = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((rf + m) * 255.0f)), 0, 255));
    g = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((gf + m) * 255.0f)), 0, 255));
    b = static_cast<unsigned char>(std::clamp(static_cast<int>(std::round((bf + m) * 255.0f)), 0, 255));
}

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
                rgbToHSV(r, g, b, h, s, v);
                value = static_cast<unsigned char>(std::round(v * 255.0f));
            } else {
                float h, s, l;
                rgbToHSL(r, g, b, h, s, l);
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
                rgbToHSV(r, g, b, h, s, v);

                unsigned char oldValue = static_cast<unsigned char>(std::round(v * 255.0f));
                unsigned char newValue = mapping[oldValue];
                float newV = newValue / 255.0f;

                hsvToRGB(h, s, newV, r, g, b);
            } else {
                float h, s, l;
                rgbToHSL(r, g, b, h, s, l);

                unsigned char oldValue = static_cast<unsigned char>(std::round(l * 255.0f));
                unsigned char newValue = mapping[oldValue];
                float newL = newValue / 255.0f;

                hslToRGB(h, s, newL, r, g, b);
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