// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Kernel.h"

/**
 * @brief Laplacian kernel for edge detection and sharpening.
 */
std::vector<std::vector<float>> Kernel::laplacian()
{
    return {
        { 0.0f, -1.0f,  0.0f},
        {-1.0f,  4.0f, -1.0f},
        { 0.0f, -1.0f,  0.0f}
    };
}

/**
 * @brief Emboss kernel (North-West direction).
 */
std::vector<std::vector<float>> Kernel::embossNW()
{
    return {
        {-2, -1, 0},
        {-1,  0, 1},
        { 0,  1, 2}
    };
}

/**
 * @brief Emboss kernel (North-East direction).
 */
std::vector<std::vector<float>> Kernel::embossNE()
{
    return {
        { 0, -1, -2},
        { 1,  0, -1},
        { 2,  1,  0}
    };
}

/**
 * @brief Emboss kernel (South-East direction).
 */
std::vector<std::vector<float>> Kernel::embossSE()
{
    return {
        { 2,  1, 0},
        { 1,  0,-1},
        { 0, -1,-2}
    };
}

/**
 * @brief Emboss kernel (South-West direction).
 */
std::vector<std::vector<float>> Kernel::embossSW()
{
    return {
        { 0,  1, 2},
        {-1,  0, 1},
        {-2, -1,0}
    };
}

/**
 * @brief Sobel kernel (X direction).
 */
std::vector<std::vector<float>> Kernel::sobelX()
{
    return {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };
}

/**
 * @brief Sobel kernel (Y direction).
 */
std::vector<std::vector<float>> Kernel::sobelY()
{
    return {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };
}

/**
 * @brief Prewitt kernel (X direction).
 */
std::vector<std::vector<float>> Kernel::prewittX()
{
    return {
        {-1, 0, 1},
        {-1, 0, 1},
        {-1, 0, 1}
    };
}

/**
 * @brief Prewitt kernel (Y direction).
 */
std::vector<std::vector<float>> Kernel::prewittY()
{
    return {
        {-1, -1, -1},
        { 0,  0,  0},
        { 1,  1,  1}
    };
}

/**
 * @brief Scharr kernel (X direction).
 */
std::vector<std::vector<float>> Kernel::scharrX()
{
    return {
        {-3,  0,  3},
        {-10, 0, 10},
        {-3,  0,  3}
    };
}

/**
 * @brief Scharr kernel (Y direction).
 */
std::vector<std::vector<float>> Kernel::scharrY()
{
    return {
        {-3, -10, -3},
        { 0,   0,  0},
        { 3,  10,  3}
    };
}

/**
 * @brief Roberts Cross kernel (X direction).
 */
std::vector<std::vector<float>> Kernel::robertsX()
{
    return {
        { 1,  0},
        { 0, -1}
    };
}

/**
 * @brief Roberts Cross kernel (Y direction).
 */
std::vector<std::vector<float>> Kernel::robertsY()
{
    return {
        { 0,  1},
        {-1,  0}
    };
}