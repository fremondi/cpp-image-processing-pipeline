#include "Kernel.h"

std::vector<std::vector<float>> Kernel::laplacian()
{
    return {
        { 0.0f, -1.0f,  0.0f},
        {-1.0f,  4.0f, -1.0f},
        { 0.0f, -1.0f,  0.0f}
    };
}