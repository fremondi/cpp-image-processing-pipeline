#include "Filters/blur/BoxBlurFilter.h"
#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Filters/colour_correction/HistogramFilter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Image/Image.h"
#include "Utils/Convolution.h"
#include "Utils/HSV_HSL.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

struct BenchmarkResult {
    std::string name;
    double baselineMs = 0.0;
    double currentMs = 0.0;
};

std::vector<int> computeCDF(const std::vector<int>& hist)
{
    std::vector<int> cdf(256, 0);
    cdf[0] = hist[0];
    for (int i = 1; i < 256; ++i) {
        cdf[i] = cdf[i - 1] + hist[i];
    }
    return cdf;
}

std::vector<unsigned char> buildEqualisationMap(const std::vector<int>& cdf, int totalPixels)
{
    std::vector<unsigned char> mapping(256, 0);

    int cdfMin = 0;
    bool found = false;
    for (int i = 0; i < 256; ++i) {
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
        for (int i = 0; i < 256; ++i) {
            mapping[i] = static_cast<unsigned char>(i);
        }
        return mapping;
    }

    for (int i = 0; i < 256; ++i) {
        float normalized = static_cast<float>(cdf[i] - cdfMin) /
                           static_cast<float>(totalPixels - cdfMin);
        if (normalized < 0.0f) normalized = 0.0f;
        if (normalized > 1.0f) normalized = 1.0f;
        const int mappedValue = static_cast<int>(std::round(normalized * 255.0f));
        mapping[i] = static_cast<unsigned char>(std::clamp(mappedValue, 0, 255));
    }

    return mapping;
}

void applyGreyscaleBaseline(Image& image)
{
    if (image.channels() == 1) {
        return;
    }
    if (image.channels() < 3) {
        throw std::runtime_error("GreyscaleFilter requires at least 3 channels.");
    }

    Image result(image.width(), image.height(), 1);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const float greyValue =
                0.2126f * image.at(x, y, 0) +
                0.7152f * image.at(x, y, 1) +
                0.0722f * image.at(x, y, 2);
            result.at(x, y, 0) =
                static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));
        }
    }

    image = std::move(result);
}

void applyThresholdBaseline(Image& image, int threshold, const std::string& colourspace)
{
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (image.channels() == 1) {
                const unsigned char value = image.at(x, y, 0);
                image.at(x, y, 0) = (value > threshold) ? 255 : 0;
            } else if (image.channels() >= 3) {
                const unsigned char r = image.at(x, y, 0);
                const unsigned char g = image.at(x, y, 1);
                const unsigned char b = image.at(x, y, 2);

                const unsigned char maxValue = std::max({r, g, b});
                const unsigned char minValue = std::min({r, g, b});
                const int intensity = (colourspace == "HSV")
                    ? static_cast<int>(maxValue)
                    : (static_cast<int>(maxValue) + static_cast<int>(minValue)) / 2;

                const unsigned char outValue = (intensity > threshold) ? 255 : 0;
                image.at(x, y, 0) = outValue;
                image.at(x, y, 1) = outValue;
                image.at(x, y, 2) = outValue;
            }
        }
    }
}

void equaliseGreyscaleBaseline(Image& image)
{
    const int totalPixels = image.width() * image.height();
    std::vector<unsigned char> values;
    values.reserve(totalPixels);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            values.push_back(image.at(x, y, 0));
        }
    }

    std::vector<int> hist(256, 0);
    for (unsigned char value : values) {
        ++hist[value];
    }

    const std::vector<int> cdf = computeCDF(hist);
    const std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            unsigned char& pixel = image.at(x, y, 0);
            pixel = mapping[pixel];
        }
    }
}

void equaliseRGBBaseline(Image& image, const std::string& colourspace)
{
    const int totalPixels = image.width() * image.height();
    std::vector<unsigned char> values;
    values.reserve(totalPixels);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const unsigned char r = image.at(x, y, 0);
            const unsigned char g = image.at(x, y, 1);
            const unsigned char b = image.at(x, y, 2);

            if (colourspace == "HSV") {
                float h = 0.0f;
                float s = 0.0f;
                float v = 0.0f;
                HSV::RGBtoHSV(r, g, b, h, s, v);
                values.push_back(static_cast<unsigned char>(std::round(v * 255.0f)));
            } else {
                float h = 0.0f;
                float s = 0.0f;
                float l = 0.0f;
                HSV::RGBtoHSL(r, g, b, h, s, l);
                values.push_back(static_cast<unsigned char>(std::round(l * 255.0f)));
            }
        }
    }

    std::vector<int> hist(256, 0);
    for (unsigned char value : values) {
        ++hist[value];
    }

    const std::vector<int> cdf = computeCDF(hist);
    const std::vector<unsigned char> mapping = buildEqualisationMap(cdf, totalPixels);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            unsigned char r = image.at(x, y, 0);
            unsigned char g = image.at(x, y, 1);
            unsigned char b = image.at(x, y, 2);

            if (colourspace == "HSV") {
                float h = 0.0f;
                float s = 0.0f;
                float v = 0.0f;
                HSV::RGBtoHSV(r, g, b, h, s, v);
                const unsigned char newValue =
                    mapping[static_cast<unsigned char>(std::round(v * 255.0f))];
                HSV::HSVtoRGB(h, s, newValue / 255.0f, r, g, b);
            } else {
                float h = 0.0f;
                float s = 0.0f;
                float l = 0.0f;
                HSV::RGBtoHSL(r, g, b, h, s, l);
                const unsigned char newValue =
                    mapping[static_cast<unsigned char>(std::round(l * 255.0f))];
                HSV::HSLtoRGB(h, s, newValue / 255.0f, r, g, b);
            }

            image.at(x, y, 0) = r;
            image.at(x, y, 1) = g;
            image.at(x, y, 2) = b;
        }
    }
}

void applyHistogramBaseline(Image& image, const std::string& colourspace)
{
    if (image.empty()) {
        throw std::runtime_error("HistogramFilter: image is empty");
    }

    if (image.isGreyscale()) {
        equaliseGreyscaleBaseline(image);
        return;
    }

    if (image.channels() >= 3) {
        equaliseRGBBaseline(image, colourspace);
        return;
    }

    throw std::runtime_error("HistogramFilter: unsupported image format");
}

void applyBoxBlurBaseline(Image& image, int kernelSize)
{
    const int numElements = kernelSize * kernelSize;
    const float weight = 1.0f / static_cast<float>(numElements);
    std::vector<std::vector<float>> kernel(
        kernelSize,
        std::vector<float>(kernelSize, weight)
    );
    Convolution::apply(image, kernel);
}

template <typename Fn>
double averageRuntimeMs(const Image& source, Fn&& fn, int repeats)
{
    Image warmup = source;
    fn(warmup);

    std::vector<double> durations;
    durations.reserve(repeats);

    for (int i = 0; i < repeats; ++i) {
        Image sample = source;
        const auto start = Clock::now();
        fn(sample);
        const auto end = Clock::now();
        durations.push_back(std::chrono::duration<double, std::milli>(end - start).count());
    }

    return std::accumulate(durations.begin(), durations.end(), 0.0) /
           static_cast<double>(durations.size());
}

void printResult(const BenchmarkResult& result)
{
    const double deltaMs = result.baselineMs - result.currentMs;
    const double speedup = (result.currentMs > 0.0) ? (result.baselineMs / result.currentMs) : 0.0;

    std::cout << std::left << std::setw(18) << result.name
              << std::right << std::fixed << std::setprecision(2)
              << std::setw(12) << result.baselineMs
              << std::setw(12) << result.currentMs
              << std::setw(12) << deltaMs
              << std::setw(10) << speedup
              << "\n";
}

} // namespace

int main()
{
    try {
        constexpr int repeats = 5;
        const Image rgbImage = Image::loadPNG("Images/tienshan.png");
        const Image greyImage = Image::loadPNG("Images/vh_ct.png");

        GreyscaleFilter greyscaleFilter;
        ThresholdFilter thresholdFilter(128, "HSV");
        HistogramFilter histogramGreyscaleFilter;
        HistogramFilter histogramRgbFilter("HSV");
        BoxBlurFilter boxBlurFilter(5);

        const std::vector<BenchmarkResult> results{
            {
                "Greyscale",
                averageRuntimeMs(rgbImage, [](Image& image) { applyGreyscaleBaseline(image); }, repeats),
                averageRuntimeMs(rgbImage, [&](Image& image) { greyscaleFilter.apply(image); }, repeats)
            },
            {
                "Threshold",
                averageRuntimeMs(rgbImage, [](Image& image) { applyThresholdBaseline(image, 128, "HSV"); }, repeats),
                averageRuntimeMs(rgbImage, [&](Image& image) { thresholdFilter.apply(image); }, repeats)
            },
            {
                "HistogramGray",
                averageRuntimeMs(greyImage, [](Image& image) { applyHistogramBaseline(image, "HSV"); }, repeats),
                averageRuntimeMs(greyImage, [&](Image& image) { histogramGreyscaleFilter.apply(image); }, repeats)
            },
            {
                "HistogramRGB",
                averageRuntimeMs(rgbImage, [](Image& image) { applyHistogramBaseline(image, "HSV"); }, repeats),
                averageRuntimeMs(rgbImage, [&](Image& image) { histogramRgbFilter.apply(image); }, repeats)
            },
            {
                "BoxBlur5x5",
                averageRuntimeMs(rgbImage, [](Image& image) { applyBoxBlurBaseline(image, 5); }, repeats),
                averageRuntimeMs(rgbImage, [&](Image& image) { boxBlurFilter.apply(image); }, repeats)
            }
        };

        std::cout << "Filter speed comparison benchmark (" << repeats << " runs averaged)\n";
        std::cout << std::left << std::setw(18) << "Filter"
                  << std::right << std::setw(12) << "Baseline"
                  << std::setw(12) << "Current"
                  << std::setw(12) << "Delta"
                  << std::setw(10) << "xFaster"
                  << "\n";

        for (const BenchmarkResult& result : results) {
            printResult(result);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Benchmark failed: " << error.what() << "\n";
        return 1;
    }
}
