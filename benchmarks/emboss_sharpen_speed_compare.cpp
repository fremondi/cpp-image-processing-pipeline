#include "Filters/emboss/EmbossFilter.h"
#include "Filters/sharpening/SharpenFilter.h"
#include "Image/Image.h"
#include "Utils/Convolution.h"
#include "Utils/HSV_HSL.h"
#include "Utils/Kernel.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

struct BenchmarkResult {
    std::string name;
    double baselineMs = 0.0;
    double currentMs = 0.0;
};

bool imagesEqual(const Image& lhs, const Image& rhs)
{
    if (lhs.width() != rhs.width() ||
        lhs.height() != rhs.height() ||
        lhs.channels() != rhs.channels() ||
        lhs.size() != rhs.size()) {
        return false;
    }

    return std::equal(lhs.data(), lhs.data() + lhs.size(), rhs.data());
}

std::size_t firstMismatchIndex(const Image& lhs, const Image& rhs)
{
    const std::size_t count = std::min(lhs.size(), rhs.size());
    for (std::size_t index = 0; index < count; ++index) {
        if (lhs.data()[index] != rhs.data()[index]) {
            return index;
        }
    }

    return count;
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

    char line[192];
    std::snprintf(
        line,
        sizeof(line),
        "%-20s%14.2f%14.2f%14.2f%12.2f\n",
        result.name.c_str(),
        result.baselineMs,
        result.currentMs,
        deltaMs,
        speedup
    );
    std::cout << line;
}

namespace baseline {

void applyConvolution(
    Image& image,
    const std::vector<std::vector<float>>& kernel,
    float scale = 1.0f,
    float bias = 0.0f
)
{
    if (image.empty()) {
        return;
    }

    const int kHeight = static_cast<int>(kernel.size());
    if (kHeight == 0) {
        throw std::invalid_argument("Convolution: Kernel cannot be empty.");
    }

    const int kWidth = static_cast<int>(kernel[0].size());
    if (kHeight != kWidth) {
        throw std::invalid_argument("Convolution: Kernel must be square.");
    }
    if (kHeight % 2 == 0) {
        throw std::invalid_argument("Convolution: Kernel size must be odd.");
    }

    const int offset = kHeight / 2;
    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const int rowStride = width * channels;

    // The preserved baseline keeps the original flattened-kernel layout and
    // two-pass border/interior traversal so benchmark deltas reflect later
    // optimisation work rather than benchmark drift.
    std::vector<float> flatKernel;
    flatKernel.reserve(static_cast<std::size_t>(kHeight) * kWidth);
    for (const auto& row : kernel) {
        if (static_cast<int>(row.size()) != kWidth) {
            throw std::invalid_argument("Convolution: Kernel rows must have equal width.");
        }
        flatKernel.insert(flatKernel.end(), row.begin(), row.end());
    }

    Image result(width, height, channels);
    const unsigned char* src = image.data();
    unsigned char* dst = result.data();
    const int interiorXStart = offset;
    const int interiorXEnd = width - offset;
    const int interiorYStart = offset;
    const int interiorYEnd = height - offset;

    auto convolveAt = [&](int x, int y, bool clampEdges) {
        const int dstBase = (y * width + x) * channels;

        for (int c = 0; c < channels; ++c) {
            float sum = 0.0f;

            for (int ky = -offset; ky <= offset; ++ky) {
                const int sampleY = clampEdges
                    ? std::clamp(y + ky, 0, height - 1)
                    : (y + ky);
                const int kernelRow = (ky + offset) * kWidth;
                const int srcRowBase = sampleY * rowStride;

                for (int kernelX = 0; kernelX < kWidth; ++kernelX) {
                    const int kx = kernelX - offset;
                    const int sampleX = clampEdges
                        ? std::clamp(x + kx, 0, width - 1)
                        : (x + kx);
                    const int srcIndex = srcRowBase + sampleX * channels + c;
                    const float weight = flatKernel[kernelRow + kernelX];
                    sum += static_cast<float>(src[srcIndex]) * weight;
                }
            }

            sum = scale * sum + bias;

            const int value = std::clamp(
                static_cast<int>(std::round(sum)),
                0,
                255
            );

            dst[dstBase + c] = static_cast<unsigned char>(value);
        }
    };

    for (int y = 0; y < height; ++y) {
        const bool isBorderRow = y < interiorYStart || y >= interiorYEnd;
        for (int x = 0; x < width; ++x) {
            if (isBorderRow || x < interiorXStart || x >= interiorXEnd) {
                convolveAt(x, y, true);
            }
        }
    }

    for (int y = interiorYStart; y < interiorYEnd; ++y) {
        for (int x = interiorXStart; x < interiorXEnd; ++x) {
            convolveAt(x, y, false);
        }
    }

    image = std::move(result);
}

void applySharpen(Image& image)
{
    if (image.empty()) {
        return;
    }

    Image original = image;
    const auto kernel = Kernel::laplacian();
    applyConvolution(image, kernel);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            for (int c = 0; c < image.channels(); ++c) {
                int value =
                    static_cast<int>(original.at(x, y, c)) +
                    static_cast<int>(image.at(x, y, c));

                value = std::clamp(value, 0, 255);
                image.at(x, y, c) = static_cast<unsigned char>(value);
            }
        }
    }
}

std::vector<std::vector<float>> embossKernel(const std::string& direction)
{
    if (direction == "NW") {
        return Kernel::embossNW();
    }
    if (direction == "NE") {
        return Kernel::embossNE();
    }
    if (direction == "SE") {
        return Kernel::embossSE();
    }
    if (direction == "SW") {
        return Kernel::embossSW();
    }

    throw std::invalid_argument("Invalid emboss direction");
}

void applyEmboss(
    Image& image,
    float strength,
    const std::string& direction,
    const std::string& colourspace
)
{
    if (image.empty()) {
        return;
    }

    if (strength <= 0.0f) {
        throw std::invalid_argument("Emboss strength must be positive.");
    }

    const auto kernel = embossKernel(direction);
    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();

    if (channels == 1) {
        applyConvolution(image, kernel, strength, 128.0f);
        return;
    }

    if (channels == 3 || channels == 4) {
        Image intensity(width, height, 1);
        std::vector<float> hue(static_cast<std::size_t>(width) * height);
        std::vector<float> saturation(static_cast<std::size_t>(width) * height);

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const unsigned char r = image.at(x, y, 0);
                const unsigned char g = image.at(x, y, 1);
                const unsigned char b = image.at(x, y, 2);

                float h = 0.0f;
                float s = 0.0f;
                float value = 0.0f;
                const int idx = y * width + x;

                if (colourspace == "HSL") {
                    HSV::RGBtoHSL(r, g, b, h, s, value);
                } else {
                    HSV::RGBtoHSV(r, g, b, h, s, value);
                }

                hue[idx] = h;
                saturation[idx] = s;
                intensity.at(x, y, 0) = static_cast<unsigned char>(value * 255.0f);
            }
        }

        applyConvolution(intensity, kernel, strength, 128.0f);

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const int idx = y * width + x;
                const float h = hue[idx];
                const float s = saturation[idx];
                const float value = intensity.at(x, y, 0) / 255.0f;

                unsigned char r = 0;
                unsigned char g = 0;
                unsigned char b = 0;

                if (colourspace == "HSL") {
                    HSV::HSLtoRGB(h, s, value, r, g, b);
                } else {
                    HSV::HSVtoRGB(h, s, value, r, g, b);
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

} // namespace baseline

BenchmarkResult benchmarkCase(
    const std::string& name,
    const Image& source,
    const std::function<void(Image&)>& baselineFn,
    const std::function<void(Image&)>& currentFn,
    int repeats
)
{
    Image baselineImage = source;
    Image currentImage = source;

    baselineFn(baselineImage);
    currentFn(currentImage);

    if (!imagesEqual(baselineImage, currentImage)) {
        const std::size_t mismatch = firstMismatchIndex(baselineImage, currentImage);
        throw std::runtime_error(
            name + " benchmark mismatch at byte " + std::to_string(mismatch)
        );
    }

    return {
        name,
        averageRuntimeMs(source, baselineFn, repeats),
        averageRuntimeMs(source, currentFn, repeats)
    };
}

int parseRepeats(int argc, char** argv)
{
    int repeats = 8;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--repeats") {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Usage: emboss_sharpen_speed_compare [--repeats N]");
            }
            repeats = std::stoi(argv[++i]);
            if (repeats <= 0) {
                throw std::invalid_argument("Repeat count must be positive.");
            }
        } else {
            throw std::invalid_argument("Usage: emboss_sharpen_speed_compare [--repeats N]");
        }
    }

    return repeats;
}

} // namespace

int main(int argc, char** argv)
{
    try {
        const int repeats = parseRepeats(argc, argv);
        const Image rgbaImage = Image::loadPNG("Images/tienshan.png");
        const Image greyscaleImage = Image::loadPNG("Images/vh_ct.png");

        SharpenFilter sharpenFilter;
        EmbossFilter embossFilter(2.5f, "NE", "HSV");

        const std::vector<BenchmarkResult> results{
            benchmarkCase(
                "SharpenGray",
                greyscaleImage,
                [](Image& image) { baseline::applySharpen(image); },
                [&](Image& image) { sharpenFilter.apply(image); },
                repeats
            ),
            benchmarkCase(
                "SharpenRGBA",
                rgbaImage,
                [](Image& image) { baseline::applySharpen(image); },
                [&](Image& image) { sharpenFilter.apply(image); },
                repeats
            ),
            benchmarkCase(
                "EmbossGray",
                greyscaleImage,
                [](Image& image) { baseline::applyEmboss(image, 2.5f, "NE", "HSV"); },
                [&](Image& image) { embossFilter.apply(image); },
                repeats
            ),
            benchmarkCase(
                "EmbossRGBA",
                rgbaImage,
                [](Image& image) { baseline::applyEmboss(image, 2.5f, "NE", "HSV"); },
                [&](Image& image) { embossFilter.apply(image); },
                repeats
            )
        };

        std::cout << "Emboss/sharpen speed comparison benchmark (" << repeats
                  << " runs averaged)\n";
        char header[192];
        std::snprintf(
            header,
            sizeof(header),
            "%-20s%14s%14s%14s%12s\n",
            "Filter",
            "Baseline",
            "Current",
            "Delta",
            "xFaster"
        );
        std::cout << header;

        for (const BenchmarkResult& result : results) {
            printResult(result);
        }

        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "emboss_sharpen_speed_compare error: " << ex.what() << "\n";
        return 1;
    }
}
