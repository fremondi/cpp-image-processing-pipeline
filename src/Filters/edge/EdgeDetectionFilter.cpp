// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/edge/EdgeDetectionFilter.h"

#include "Image/Image.h"
#include "../../Utils/Kernel.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

EdgeDetectionFilter::EdgeDetectionFilter(const std::string& type)
    : type_(parseType(type)) {}

void EdgeDetectionFilter::apply(Image& image) {
    if (image.empty()) {
        return;
    }

    // Work from a dedicated 1-channel image so all detectors operate on the
    // same input representation regardless of the original colour format.
    const Image source = toGreyscaleSingleChannel(image);
    const KernelPair kernelPair = kernels(type_);
    const float maxGx = maxAxisResponse(kernelPair.xKernel);
    const float maxGy = maxAxisResponse(kernelPair.yKernel);
    const float maxMagnitude = std::hypot(maxGx, maxGy);
    const float normalizationScale = (maxMagnitude > 0.0f) ? (255.0f / maxMagnitude) : 0.0f;
    auto flattenKernel = [](const KernelMatrix& kernel) {
        std::vector<float> flatKernel;
        std::size_t totalSize = 0;
        for (const auto& row : kernel) {
            totalSize += row.size();
        }

        flatKernel.reserve(totalSize);
        for (const auto& row : kernel) {
            flatKernel.insert(flatKernel.end(), row.begin(), row.end());
        }

        return flatKernel;
    };
    const std::vector<float> xKernel = flattenKernel(kernelPair.xKernel);
    const std::vector<float> yKernel = flattenKernel(kernelPair.yKernel);
    const int kernelHeight = static_cast<int>(kernelPair.xKernel.size());
    const int kernelWidth = static_cast<int>(kernelPair.xKernel[0].size());
    const int width = source.width();
    const int height = source.height();
    const int interiorXStart = kernelPair.anchorX;
    const int interiorXEnd = width - (kernelWidth - kernelPair.anchorX - 1);
    const int interiorYStart = kernelPair.anchorY;
    const int interiorYEnd = height - (kernelHeight - kernelPair.anchorY - 1);
    const unsigned char* src = source.data();

    Image result(width, height, 1);
    unsigned char* dst = result.data();

    auto detectAt = [&](int x, int y, bool clampEdges) {
        float gx = 0.0f;
        float gy = 0.0f;

        for (int ky = 0; ky < kernelHeight; ++ky) {
            const int sampleY = clampEdges
                ? std::clamp(y + ky - kernelPair.anchorY, 0, height - 1)
                : (y + ky - kernelPair.anchorY);
            const int srcRowBase = sampleY * width;
            const int kernelRowBase = ky * kernelWidth;

            for (int kx = 0; kx < kernelWidth; ++kx) {
                const int sampleX = clampEdges
                    ? std::clamp(x + kx - kernelPair.anchorX, 0, width - 1)
                    : (x + kx - kernelPair.anchorX);
                const float sample = static_cast<float>(src[srcRowBase + sampleX]);
                const int kernelIndex = kernelRowBase + kx;
                gx += sample * xKernel[kernelIndex];
                gy += sample * yKernel[kernelIndex];
            }
        }

        // Each detector has its own theoretical maximum response, so
        // normalise against the kernel weights instead of image content.
        const float magnitude = std::sqrt(gx * gx + gy * gy);
        const float normalized = magnitude * normalizationScale;
        const int clamped =
            static_cast<int>(std::round(std::clamp(normalized, 0.0f, 255.0f)));
        dst[y * width + x] = static_cast<unsigned char>(clamped);
    };

    for (int y = 0; y < height; ++y) {
        const bool isBorderRow = y < interiorYStart || y >= interiorYEnd;
        for (int x = 0; x < width; ++x) {
            if (isBorderRow || x < interiorXStart || x >= interiorXEnd) {
                detectAt(x, y, true);
            }
        }
    }

    for (int y = interiorYStart; y < interiorYEnd; ++y) {
        for (int x = interiorXStart; x < interiorXEnd; ++x) {
            detectAt(x, y, false);
        }
    }

    image = std::move(result);
}

std::string EdgeDetectionFilter::name() const {
    switch (type_) {
        case Type::Sobel:
            return "Sobel";
        case Type::Prewitt:
            return "Prewitt";
        case Type::Scharr:
            return "Scharr";
        case Type::RobertsCross:
            return "RobertsCross";
    }

    return "Edge";
}

EdgeDetectionFilter::Type EdgeDetectionFilter::parseType(const std::string& type) {
    if (type == "Sobel") {
        return Type::Sobel;
    }
    if (type == "Prewitt") {
        return Type::Prewitt;
    }
    if (type == "Scharr") {
        return Type::Scharr;
    }
    if (type == "RobertsCross" || type == "Roberts") {
        return Type::RobertsCross;
    }

    throw std::invalid_argument("Unsupported edge filter type: " + type);
}

EdgeDetectionFilter::KernelPair EdgeDetectionFilter::kernels(Type type) {
    switch (type) {
        case Type::Sobel:
            // Standard 3x3 Sobel kernels from the assignment brief.
            return {
                Kernel::sobelX(),
                Kernel::sobelY(),
                1,
                1
            };
        case Type::Prewitt:
            // Standard 3x3 Prewitt kernels from the assignment brief.
            return {
                Kernel::prewittX(),
                Kernel::prewittY(),
                1,
                1
            };
        case Type::Scharr:
            // Scharr gives stronger central weighting than Sobel/Prewitt.
            return {
                Kernel::scharrX(),
                Kernel::scharrY(),
                1,
                1
            };
        case Type::RobertsCross:
            // Roberts' Cross uses a 2x2 diagonal stencil, so its anchor is the
            // top-left sample instead of a centred 3x3 position.
            return {
                Kernel::robertsX(),
                Kernel::robertsY(),
                0,
                0
            };
    }

    throw std::invalid_argument("Unsupported edge filter type.");
}

Image EdgeDetectionFilter::toGreyscaleSingleChannel(const Image& image) {
    if (image.channels() == 1) {
        return image;
    }

    Image greyscale(image.width(), image.height(), 1);
    unsigned char* dst = greyscale.data();
    const unsigned char* src = image.data();

    if (image.channels() >= 3) {
        const int pixelCount = image.width() * image.height();
        const int channels = image.channels();

        for (int pixelIndex = 0; pixelIndex < pixelCount; ++pixelIndex) {
            const int base = pixelIndex * channels;
            const float greyValue =
                0.2126f * src[base] +
                0.7152f * src[base + 1] +
                0.0722f * src[base + 2];
            dst[pixelIndex] = static_cast<unsigned char>(std::clamp(greyValue, 0.0f, 255.0f));
        }

        return greyscale;
    }

    // Fall back to the first channel for uncommon greyscale+alpha style inputs.
    for (int pixelIndex = 0; pixelIndex < image.width() * image.height(); ++pixelIndex) {
        dst[pixelIndex] = src[pixelIndex * image.channels()];
    }

    return greyscale;
}

float EdgeDetectionFilter::maxAxisResponse(const KernelMatrix& kernel) {
    float positiveWeights = 0.0f;
    float negativeWeights = 0.0f;

    for (const auto& row : kernel) {
        for (float weight : row) {
            if (weight > 0) {
                positiveWeights += weight;
            } else {
                negativeWeights += -weight;
            }
        }
    }

    // The largest response happens when all weights of one sign sample 255 and
    // all weights of the opposite sign sample 0. This gives a stable,
    // detector-specific normalisation factor independent of the input image.
    return 255.0f * std::max(positiveWeights, negativeWeights);
}
