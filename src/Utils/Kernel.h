#ifndef KERNEL_H
#define KERNEL_H

#include <vector>

class Kernel {
public:

    // Returns the 3x3 Laplacian kernel used for sharpening
    static std::vector<std::vector<float>> laplacian();

};

#endif