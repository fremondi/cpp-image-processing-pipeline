#include "Kernel.h"

std::vector<std::vector<float>> Kernel::laplacian()
{
    return {
        { 0.0f, -1.0f,  0.0f},
        {-1.0f,  4.0f, -1.0f},
        { 0.0f, -1.0f,  0.0f}
    };
}

std::vector<std::vector<float>> Kernel::embossNW()
{
    return {
        {-2, -1, 0},
        {-1,  0, 1},
        { 0,  1, 2}
    };
}

std::vector<std::vector<float>> Kernel::embossNE()
{
    return {
        { 0, -1, -2},
        { 1,  0, -1},
        { 2,  1,  0}
    };
}

std::vector<std::vector<float>> Kernel::embossSE()
{
    return {
        { 2,  1, 0},
        { 1,  0,-1},
        { 0, -1,-2}
    };
}

std::vector<std::vector<float>> Kernel::embossSW()
{
    return {
        { 0,  1, 2},
        {-1,  0, 1},
        {-2, -1,0}
    };
}