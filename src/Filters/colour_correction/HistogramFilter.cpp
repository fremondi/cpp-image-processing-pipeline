#include "Filters/colour_correction/HistogramFilter.h"
#include "Image/Image.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

// RGB -> HSV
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

    v = maxVal;

    if (maxVal == 0.0f) {
        s = 0.0f;
    } else {
        s = delta / maxVal;
    }

    if (delta == 0.0f) {
        h = 0.0f;
    } else if (maxVal == rf) {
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

// HSV -> RGB
void hsvToRGB(
    float h,
    float s,
    float v,
    unsigned char& r,
    unsigned char& g,
    unsigned char& b
)
{
    float c = v * s;
    float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = v - c;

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

    r = static_cast<unsigned char>((rf + m) * 255.0f);
    g = static_cast<unsigned char>((gf + m) * 255.0f);
    b = static_cast<unsigned char>((bf + m) * 255.0f);
}

// RGB -> HSL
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

    l = (maxVal + minVal) / 2.0f;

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

// HSL -> RGB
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
    float m = l - c / 2.0f;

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

    r = static_cast<unsigned char>((rf + m) * 255.0f);
    g = static_cast<unsigned char>((gf + m) * 255.0f);
    b = static_cast<unsigned char>((bf + m) * 255.0f);
}

// 1. histogram
std::vector<int> computeHistogram(const std::vector<unsigned char>& values)
{
    std::vector<int> hist(256, 0);

    for (unsigned char value : values) {
        hist[value]++;
    }

    return hist;
}

// 2. CDF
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

// 3. equalisation mapping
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

    if (totalPixels == cdfMin) {
        return mapping;
    }

    for (int i = 0; i < 256; i++) {
        float normalized = static_cast<float>(cdf[i] - cdfMin) /
                           static_cast<float>(totalPixels - cdfMin);

        if (normalized < 0.0f) normalized = 0.0f;
        if (normalized > 1.0f) normalized = 1.0f;

        mapping[i] = static_cast<unsigned char>(normalized * 255.0f);
    }

    return mapping;
}

// 4. greyscale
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

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            values.push_back(image.at(x, y, 0));
        }
    }

    std::vector<int> hist = computeHistogram(values);
    std::vector<int> cdf = computeCDF(hist);
    std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char& pixel = image.at(x, y, 0);
            pixel = mapping[pixel];
        }
    }
}

// 5. RGB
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

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            unsigned char value = 0;

            if (colourspace == "HSV") {
                float h, s, v;
                rgbToHSV(r, g, b, h, s, v);
                value = static_cast<unsigned char>(v * 255.0f);
            } else {
                float h, s, l;
                rgbToHSL(r, g, b, h, s, l);
                value = static_cast<unsigned char>(l * 255.0f);
            }

            values.push_back(value);
        }
    }

    std::vector<int> hist = computeHistogram(values);
    std::vector<int> cdf = computeCDF(hist);
    std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            if (colourspace == "HSV") {
                float h, s, v;
                rgbToHSV(r, g, b, h, s, v);

                unsigned char oldValue = static_cast<unsigned char>(v * 255.0f);
                unsigned char newValue = mapping[oldValue];
                float newV = newValue / 255.0f;

                hsvToRGB(h, s, newV, r, g, b);
            } else {
                float h, s, l;
                rgbToHSL(r, g, b, h, s, l);

                unsigned char oldValue = static_cast<unsigned char>(l * 255.0f);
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