#include "Filters/edge/EdgeDetectionFilter.h"
#include "Image/Image.h"
#include "Projection/projections/AIPProjection.h"
#include "Projection/projections/MedianAIPProjection.h"
#include "Utils/Kernel.h"
#include "Utils/hist_median.h"
#include "Volume/Volume.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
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
    for (std::size_t index = 0; index < lhs.size(); ++index) {
        if (lhs.data()[index] != rhs.data()[index]) {
            return index;
        }
    }

    return lhs.size();
}

Image makeEdgeImage(int width, int height)
{
    std::vector<unsigned char> data(static_cast<std::size_t>(width) * height * 4);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const std::size_t base = (static_cast<std::size_t>(y) * width + x) * 4;
            data[base] = static_cast<unsigned char>((x * 13 + y * 7) % 256);
            data[base + 1] = static_cast<unsigned char>((x * 5 + y * 17) % 256);
            data[base + 2] = static_cast<unsigned char>((x ^ y) % 256);
            data[base + 3] = static_cast<unsigned char>(255 - ((x + y) % 128));
        }
    }

    return Image(width, height, 4, std::move(data));
}

Volume makeVolume(int width, int height, int depth, int channels)
{
    std::vector<Image> slices;
    slices.reserve(depth);

    for (int z = 0; z < depth; ++z) {
        std::vector<unsigned char> data(static_cast<std::size_t>(width) * height * channels);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    const std::size_t index =
                        ((static_cast<std::size_t>(y) * width + x) * channels) + c;
                    data[index] = static_cast<unsigned char>(
                        (x * 11 + y * 3 + z * 19 + c * 47 + ((x * y + z) % 29)) % 256
                    );
                }
            }
        }

        slices.emplace_back(width, height, channels, std::move(data));
    }

    return Volume(std::move(slices));
}

template <typename Fn>
double averageImageRuntimeMs(const Image& source, Fn&& fn, int repeats)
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

template <typename Fn>
double averageVolumeRuntimeMs(const Volume& source, Fn&& fn, int repeats)
{
    Volume warmup = source;
    fn(warmup);

    std::vector<double> durations;
    durations.reserve(repeats);

    for (int i = 0; i < repeats; ++i) {
        Volume sample = source;
        const auto start = Clock::now();
        fn(sample);
        const auto end = Clock::now();
        durations.push_back(std::chrono::duration<double, std::milli>(end - start).count());
    }

    return std::accumulate(durations.begin(), durations.end(), 0.0) /
           static_cast<double>(durations.size());
}

void printResults(const std::vector<BenchmarkResult>& results)
{
    std::cout << "Operation | Baseline ms | Current ms | Speedup\n";

    for (const auto& result : results) {
        const double speedup =
            (result.currentMs > 0.0) ? (result.baselineMs / result.currentMs) : 0.0;
        char baselineText[32];
        char currentText[32];
        char speedupText[32];

        std::snprintf(baselineText, sizeof(baselineText), "%.3f", result.baselineMs);
        std::snprintf(currentText, sizeof(currentText), "%.3f", result.currentMs);
        std::snprintf(speedupText, sizeof(speedupText), "%.3fx", speedup);

        std::cout << result.name
                  << " | " << baselineText
                  << " | " << currentText
                  << " | " << speedupText
                  << "\n";
    }
}

namespace baseline {

using KernelMatrix = std::vector<std::vector<float>>;

struct KernelPair {
    KernelMatrix xKernel;
    KernelMatrix yKernel;
    int anchorX = 0;
    int anchorY = 0;
};

std::pair<int, int> slabBounds(const Volume& volume, int zStart, int zEnd)
{
    if (volume.empty()) {
        throw std::invalid_argument("Projection cannot be applied to an empty volume.");
    }

    if (zStart == -1 && zEnd == -1) {
        return {0, volume.depth() - 1};
    }

    if (zStart < 0 || zEnd < 0 || zStart > zEnd || zEnd >= volume.depth()) {
        throw std::out_of_range("Projection slab is out of range.");
    }

    return {zStart, zEnd};
}

KernelPair kernels(const std::string& type)
{
    if (type == "Sobel") {
        return {Kernel::sobelX(), Kernel::sobelY(), 1, 1};
    }
    if (type == "Prewitt") {
        return {Kernel::prewittX(), Kernel::prewittY(), 1, 1};
    }
    if (type == "Scharr") {
        return {Kernel::scharrX(), Kernel::scharrY(), 1, 1};
    }
    if (type == "RobertsCross" || type == "Roberts") {
        return {Kernel::robertsX(), Kernel::robertsY(), 0, 0};
    }

    throw std::invalid_argument("Unsupported edge filter type: " + type);
}

float maxAxisResponse(const KernelMatrix& kernel)
{
    float positiveWeights = 0.0f;
    float negativeWeights = 0.0f;

    for (const auto& row : kernel) {
        for (float weight : row) {
            if (weight > 0.0f) {
                positiveWeights += weight;
            } else {
                negativeWeights += -weight;
            }
        }
    }

    return 255.0f * std::max(positiveWeights, negativeWeights);
}

Image toGreyscaleSingleChannel(const Image& image)
{
    Image greyscale(image.width(), image.height(), 1);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (image.channels() == 1) {
                greyscale.at(x, y, 0) = image.at(x, y, 0);
            } else if (image.channels() >= 3) {
                const float greyValue =
                    0.2126f * image.at(x, y, 0) +
                    0.7152f * image.at(x, y, 1) +
                    0.0722f * image.at(x, y, 2);
                greyscale.at(x, y, 0) =
                    static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));
            } else {
                greyscale.at(x, y, 0) = image.at(x, y, 0);
            }
        }
    }

    return greyscale;
}

float convolveAt(const Image& image, int x, int y,
                 const KernelMatrix& kernel, int anchorX, int anchorY)
{
    float sum = 0.0f;

    for (int ky = 0; ky < static_cast<int>(kernel.size()); ++ky) {
        for (int kx = 0; kx < static_cast<int>(kernel[ky].size()); ++kx) {
            const int sampleX = x + kx - anchorX;
            const int sampleY = y + ky - anchorY;

            sum += static_cast<float>(image.getExtended(sampleX, sampleY, 0)) *
                   static_cast<float>(kernel[ky][kx]);
        }
    }

    return sum;
}

void applyEdge(Image& image, const std::string& type)
{
    if (image.empty()) {
        return;
    }

    const Image source = toGreyscaleSingleChannel(image);
    const KernelPair kernelPair = kernels(type);
    const float maxGx = maxAxisResponse(kernelPair.xKernel);
    const float maxGy = maxAxisResponse(kernelPair.yKernel);
    const float maxMagnitude = std::hypot(maxGx, maxGy);

    Image result(source.width(), source.height(), 1);

    for (int y = 0; y < source.height(); ++y) {
        for (int x = 0; x < source.width(); ++x) {
            const float gx = convolveAt(
                source, x, y, kernelPair.xKernel, kernelPair.anchorX, kernelPair.anchorY
            );
            const float gy = convolveAt(
                source, x, y, kernelPair.yKernel, kernelPair.anchorX, kernelPair.anchorY
            );

            const float magnitude = std::hypot(gx, gy);
            const float normalized =
                (maxMagnitude > 0.0f) ? (magnitude * 255.0f / maxMagnitude) : 0.0f;
            const int clamped =
                static_cast<int>(std::round(std::clamp(normalized, 0.0f, 255.0f)));
            result.at(x, y, 0) = static_cast<unsigned char>(clamped);
        }
    }

    image = std::move(result);
}

Image applyAIP(const Volume& volume, int zStart = -1, int zEnd = -1)
{
    const auto [start, end] = slabBounds(volume, zStart, zEnd);
    const std::uint64_t sampleCount = static_cast<std::uint64_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    std::vector<std::uint32_t> sums(output.size(), 0);

    for (int z = start; z <= end; ++z) {
        const unsigned char* sliceData = volume.slice(z).data();
        for (std::size_t index = 0; index < sums.size(); ++index) {
            sums[index] += sliceData[index];
        }
    }

    unsigned char* dst = output.data();
    for (std::size_t index = 0; index < sums.size(); ++index) {
        dst[index] = static_cast<unsigned char>(sums[index] / sampleCount);
    }

    return output;
}

Image applyMedianAIP(const Volume& volume, int zStart = -1, int zEnd = -1)
{
    const auto [start, end] = slabBounds(volume, zStart, zEnd);
    const std::size_t sampleCount = static_cast<std::size_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    std::array<int, 256> counts = {};

    for (int y = 0; y < volume.height(); ++y) {
        for (int x = 0; x < volume.width(); ++x) {
            for (int c = 0; c < output.channels(); ++c) {
                counts.fill(0);

                for (int z = start; z <= end; ++z) {
                    ++counts[volume.at(x, y, z, c)];
                }

                output.at(x, y, c) =
                    HistogramMedian::findMedianFromHistogram(counts, sampleCount);
            }
        }
    }

    return output;
}

}  // namespace baseline

BenchmarkResult benchmarkMedianProjection(const Volume& source, int repeats)
{
    MedianAIPProjection currentProjection;

    auto baselineFn = [](const Volume& volume) {
        return baseline::applyMedianAIP(volume);
    };
    auto currentFn = [&](const Volume& volume) {
        return currentProjection.apply(volume);
    };

    if (!imagesEqual(baselineFn(source), currentFn(source))) {
        throw std::runtime_error("Median projection benchmark mismatch between baseline and current output.");
    }

    return {
        "Median Projection",
        averageVolumeRuntimeMs(source, [&](Volume& volume) {
            Image output = baselineFn(volume);
            (void)output;
        }, repeats),
        averageVolumeRuntimeMs(source, [&](Volume& volume) {
            Image output = currentFn(volume);
            (void)output;
        }, repeats)
    };
}

BenchmarkResult benchmarkAverageProjection(const Volume& source, int repeats)
{
    AIPProjection currentProjection;

    auto baselineFn = [](const Volume& volume) {
        return baseline::applyAIP(volume);
    };
    auto currentFn = [&](const Volume& volume) {
        return currentProjection.apply(volume);
    };

    if (!imagesEqual(baselineFn(source), currentFn(source))) {
        throw std::runtime_error("Average projection benchmark mismatch between baseline and current output.");
    }

    return {
        "Average Projection",
        averageVolumeRuntimeMs(source, [&](Volume& volume) {
            Image output = baselineFn(volume);
            (void)output;
        }, repeats),
        averageVolumeRuntimeMs(source, [&](Volume& volume) {
            Image output = currentFn(volume);
            (void)output;
        }, repeats)
    };
}

BenchmarkResult benchmarkEdgeDetection(const Image& source, int repeats)
{
    EdgeDetectionFilter currentFilter("Sobel");

    auto baselineFn = [](Image& image) {
        baseline::applyEdge(image, "Sobel");
    };
    auto currentFn = [&](Image& image) {
        currentFilter.apply(image);
    };

    Image baselineImage = source;
    Image currentImage = source;
    baselineFn(baselineImage);
    currentFn(currentImage);
    if (!imagesEqual(baselineImage, currentImage)) {
        const std::size_t mismatchIndex = firstMismatchIndex(baselineImage, currentImage);
        const int x = static_cast<int>(mismatchIndex % baselineImage.width());
        const int y = static_cast<int>(mismatchIndex / baselineImage.width());
        throw std::runtime_error(
            "Edge detection benchmark mismatch at (" + std::to_string(x) + ", " +
            std::to_string(y) + "): baseline=" +
            std::to_string(static_cast<int>(baselineImage.data()[mismatchIndex])) +
            ", current=" +
            std::to_string(static_cast<int>(currentImage.data()[mismatchIndex]))
        );
    }

    return {
        "Edge Detection",
        averageImageRuntimeMs(source, baselineFn, repeats),
        averageImageRuntimeMs(source, currentFn, repeats)
    };
}

int parseRepeats(int argc, char** argv)
{
    int repeats = 8;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--repeats" && i + 1 < argc) {
            repeats = std::stoi(argv[++i]);
        } else {
            throw std::invalid_argument("Usage: edge_projection_speed_compare [--repeats N]");
        }
    }

    if (repeats <= 0) {
        throw std::invalid_argument("Repeat count must be positive.");
    }

    return repeats;
}

}  // namespace

int main(int argc, char** argv)
{
    try {
        const int repeats = parseRepeats(argc, argv);
        const Image edgeImage = makeEdgeImage(1024, 1024);
        const Volume averageVolume = makeVolume(192, 192, 64, 3);
        const Volume medianVolume = makeVolume(160, 160, 64, 1);

        std::cout << "Edge/projection speed comparison benchmark (" << repeats
                  << " runs averaged)\n";
        std::cout << "Baselines mirror the immediate pre-optimization implementations.\n\n";

        const std::vector<BenchmarkResult> results = {
            benchmarkEdgeDetection(edgeImage, repeats),
            benchmarkAverageProjection(averageVolume, repeats),
            benchmarkMedianProjection(medianVolume, repeats)
        };

        printResults(results);
        return 0;
    }
    catch (const std::exception& ex) {
        std::cerr << "edge_projection_speed_compare error: " << ex.what() << "\n";
        return 1;
    }
}
