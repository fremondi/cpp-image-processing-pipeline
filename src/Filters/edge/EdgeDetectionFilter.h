#pragma once

#include "Filters/Filter.h"

#include <string>
#include <vector>

/**
 * @brief Edge detector supporting Sobel, Prewitt, Scharr, and Roberts' Cross.
 *
 * RGB/RGBA inputs are first converted to a single-channel greyscale image using
 * the standard luminance weights. Convolution uses the project's "extend"
 * boundary handling through Image::getExtended().
 */
class EdgeDetectionFilter : public Filter {
public:
    explicit EdgeDetectionFilter(const std::string& type);

    void apply(Image& image) override;
    std::string name() const override;

private:
    enum class Type {
        Sobel,
        Prewitt,
        Scharr,
        RobertsCross
    };

    using Kernel = std::vector<std::vector<int>>;

    struct KernelPair {
        Kernel xKernel;
        Kernel yKernel;
        int anchorX = 0;
        int anchorY = 0;
    };

    static Type parseType(const std::string& type);
    static KernelPair kernels(Type type);
    static Image toGreyscaleSingleChannel(const Image& image);
    static float convolveAt(const Image& image, int x, int y,
                            const Kernel& kernel, int anchorX, int anchorY);
    static float maxAxisResponse(const Kernel& kernel);

    Type type_;
};
