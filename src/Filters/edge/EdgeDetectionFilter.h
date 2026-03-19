// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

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
 *
 * Design note:
 *  - This filter always produces a 1-channel output image.
 *  - GreyscaleFilter also produces a 1-channel image, but this helper keeps
 *    its own luminance conversion path so edge detection does not need to
 *    mutate the caller's image first.
 */
class EdgeDetectionFilter : public Filter {
public:
    /**
     * @brief Build an edge detector from a user-facing type name.
     * @param type One of "Sobel", "Prewitt", "Scharr", or "RobertsCross".
     */
    explicit EdgeDetectionFilter(const std::string& type);

    /**
     * @brief Apply the selected edge detector and replace the image in-place.
     */
    void apply(Image& image) override;

    /**
     * @brief Human-readable detector name.
     */
    std::string name() const override;

private:
    /// Internal enum used after validating the user-facing string.
    enum class Type {
        Sobel,
        Prewitt,
        Scharr,
        RobertsCross
    };

    /// Kernel matrix representation (float for consistency with convolution)
    using KernelMatrix = std::vector<std::vector<float>>;

    struct KernelPair {
        KernelMatrix xKernel;      ///< Horizontal-gradient kernel.
        KernelMatrix yKernel;      ///< Vertical-gradient kernel.
        int anchorX = 0;           ///< Kernel sample treated as the current pixel in x.
        int anchorY = 0;           ///< Kernel sample treated as the current pixel in y.
    };

    /// Parse and validate the detector name given by the CLI.
    static Type parseType(const std::string& type);

    /// Return the pair of gradient kernels for the selected detector.
    static KernelPair kernels(Type type);

    /// Convert any supported input image into a single-channel greyscale image.
    static Image toGreyscaleSingleChannel(const Image& image);

    /// Evaluate one convolution kernel at a single output pixel.
    static float convolveAt(const Image& image, int x, int y,
                            const KernelMatrix& kernel, int anchorX, int anchorY);

    /// Compute the largest possible absolute response for one kernel axis.
    static float maxAxisResponse(const KernelMatrix& kernel);

    Type type_;
};