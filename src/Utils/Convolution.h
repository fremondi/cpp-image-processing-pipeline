// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "Image/Image.h"
#include <vector>

/**
 * @brief Utility class for applying 2D convolution matrices to images.
 *
 * The convolution result can optionally be scaled and shifted:
 *
 *     output = scale * (kernel * image) + bias
 *
 * This allows filters such as emboss to implement:
 *
 *     I_emboss = S * (G * I) + 128
 *
 * where S is the user-defined strength and G is the emboss kernel.
 */
class Convolution {
public:

    /**
     * @brief Applies a 2D convolution kernel to the given image in-place.
     *
     * Uses extend-padding boundary handling: out-of-range samples are clamped
     * to the nearest valid edge pixel.
     * Each channel is processed independently.
     *
     * @param image The image to modify.
     * @param kernel Square kernel matrix with odd dimensions (3x3, 5x5, etc).
     * @param scale Optional scaling factor applied after convolution.
     * @param bias Optional offset added after convolution.
     *
     * @throws std::invalid_argument if the kernel is invalid.
     */
    static void apply(
        Image& image,
        const std::vector<std::vector<float>>& kernel,
        float scale = 1.0f,
        float bias = 0.0f
    );

    /**
     * @brief Applies a pre-flattened square kernel to the given image in-place.
     *
     * This overload avoids rebuilding the contiguous kernel representation when
     * callers already cache it, which is useful for repeatedly applied filters
     * such as box blur in benchmarks or batch processing.
     */
    static void applyFlat(
        Image& image,
        const std::vector<float>& flatKernel,
        int kernelSize,
        float scale = 1.0f,
        float bias = 0.0f
    );

private:
    Convolution() = default;
};
