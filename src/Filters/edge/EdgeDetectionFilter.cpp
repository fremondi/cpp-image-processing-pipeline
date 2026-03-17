#include "Filters/edge/EdgeDetectionFilter.h"

#include "Image/Image.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

// Convert one source pixel to luminance without changing the original image.
// Edge detection needs a true single-channel working image, so we cannot reuse
// GreyscaleFilter directly because that filter preserves a 3-channel layout.
unsigned char greyscaleValue(const Image& image, int x, int y) {
    if (image.channels() == 1) {
        return image.at(x, y, 0);
    }

    if (image.channels() >= 3) {
        const float grey =
            0.2126f * image.at(x, y, 0) +
            0.7152f * image.at(x, y, 1) +
            0.0722f * image.at(x, y, 2);

        return static_cast<unsigned char>(std::clamp(grey, 0.0f, 255.0f));
    }

    // Fall back to the first channel for uncommon greyscale+alpha style inputs.
    return image.at(x, y, 0);
}

}  // namespace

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

    Image result(source.width(), source.height(), 1);

    for (int y = 0; y < source.height(); ++y) {
        for (int x = 0; x < source.width(); ++x) {
            const float gx = convolveAt(source, x, y,
                                        kernelPair.xKernel,
                                        kernelPair.anchorX,
                                        kernelPair.anchorY);
            const float gy = convolveAt(source, x, y,
                                        kernelPair.yKernel,
                                        kernelPair.anchorX,
                                        kernelPair.anchorY);

            // Each detector has its own theoretical maximum response, so
            // normalise against the kernel weights instead of image content.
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
                {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}},
                {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}},
                1,
                1
            };
        case Type::Prewitt:
            // Standard 3x3 Prewitt kernels from the assignment brief.
            return {
                {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}},
                {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}},
                1,
                1
            };
        case Type::Scharr:
            // Scharr gives stronger central weighting than Sobel/Prewitt.
            return {
                {{-3, 0, 3}, {-10, 0, 10}, {-3, 0, 3}},
                {{-3, -10, -3}, {0, 0, 0}, {3, 10, 3}},
                1,
                1
            };
        case Type::RobertsCross:
            // Roberts' Cross uses a 2x2 diagonal stencil, so its anchor is the
            // top-left sample instead of a centred 3x3 position.
            return {
                {{1, 0}, {0, -1}},
                {{0, 1}, {-1, 0}},
                0,
                0
            };
    }

    throw std::invalid_argument("Unsupported edge filter type.");
}

Image EdgeDetectionFilter::toGreyscaleSingleChannel(const Image& image) {
    Image greyscale(image.width(), image.height(), 1);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            greyscale.at(x, y, 0) = greyscaleValue(image, x, y);
        }
    }

    return greyscale;
}

float EdgeDetectionFilter::convolveAt(const Image& image, int x, int y,
                                      const Kernel& kernel,
                                      int anchorX, int anchorY) {
    float sum = 0.0f;

    for (int ky = 0; ky < static_cast<int>(kernel.size()); ++ky) {
        for (int kx = 0; kx < static_cast<int>(kernel[ky].size()); ++kx) {
            // Shift from kernel coordinates into source-image coordinates using
            // the configured anchor for this detector.
            const int sampleX = x + kx - anchorX;
            const int sampleY = y + ky - anchorY;

            sum += static_cast<float>(image.getExtended(sampleX, sampleY, 0)) *
                   static_cast<float>(kernel[ky][kx]);
        }
    }

    return sum;
}

float EdgeDetectionFilter::maxAxisResponse(const Kernel& kernel) {
    float positiveWeights = 0.0f;
    float negativeWeights = 0.0f;

    for (const auto& row : kernel) {
        for (int weight : row) {
            if (weight > 0) {
                positiveWeights += static_cast<float>(weight);
            } else {
                negativeWeights += static_cast<float>(-weight);
            }
        }
    }

    // The largest response happens when all weights of one sign sample 255 and
    // all weights of the opposite sign sample 0. This gives a stable,
    // detector-specific normalisation factor independent of the input image.
    return 255.0f * std::max(positiveWeights, negativeWeights);
}
