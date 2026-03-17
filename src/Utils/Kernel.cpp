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