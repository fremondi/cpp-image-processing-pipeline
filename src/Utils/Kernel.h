#ifndef KERNEL_H
#define KERNEL_H

#include <vector>

/**
 * @brief A utility class providing standard 3x3 convolution kernels.
 *
 * This class contains static methods that return pre-defined 2D matrices 
 * (kernels) used for spatial image filtering. These kernels are passed into 
 * a convolution function to achieve effects like sharpening, edge detection, 
 * and directional embossing.
 */
class Kernel {
public:

    // Returns the 3x3 Laplacian kernel used for sharpening
    static std::vector<std::vector<float>> laplacian();

    static std::vector<std::vector<float>> embossNW();
    static std::vector<std::vector<float>> embossNE();
    static std::vector<std::vector<float>> embossSE();
    static std::vector<std::vector<float>> embossSW();

};

#endif