// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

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

    // 3x3 Laplacian kernel used for sharpening
    static std::vector<std::vector<float>> laplacian();

    // Emboss kernels
    static std::vector<std::vector<float>> embossNW();
    static std::vector<std::vector<float>> embossNE();
    static std::vector<std::vector<float>> embossSE();
    static std::vector<std::vector<float>> embossSW();

    // Sobel kernels
    static std::vector<std::vector<float>> sobelX();
    static std::vector<std::vector<float>> sobelY();

    // Prewitt kernels
    static std::vector<std::vector<float>> prewittX();
    static std::vector<std::vector<float>> prewittY();

    // Scharr kernels
    static std::vector<std::vector<float>> scharrX();
    static std::vector<std::vector<float>> scharrY();

    // Roberts Cross kernels
    static std::vector<std::vector<float>> robertsX();
    static std::vector<std::vector<float>> robertsY();
};

#endif