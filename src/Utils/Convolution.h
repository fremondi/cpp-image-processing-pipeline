#pragma once

<<<<<<< HEAD:src/utils/Convolution.h
#include "Image/Image.h"
=======
#include "../Image/Image.h"
>>>>>>> main:src/Utils/Convolution.h
#include <vector>

/**
 * @brief Utility class for applying 2D convolution matrices to images.
 */
class Convolution {
public:
    /**
     * @brief Applies a 2D convolution kernel to the given image in-place.
     * * This function uses the "extend" edge handling policy (via Image::getExtended).
     * It operates on all channels independently.
     * * @param image The image to modify in-place.
     * @param kernel A 2D vector of floats representing the weights. 
     * Must be a square matrix with odd dimensions (e.g., 3x3, 5x5).
     * * @throws std::invalid_argument if the kernel is invalid (empty, non-square, or even size).
     */
    static void apply(Image& image, const std::vector<std::vector<float>>& kernel);

private:
    // Prevent instantiation as this is a stateless utility class.
    Convolution() = default;
};