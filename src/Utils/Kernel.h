#ifndef KERNEL_H
#define KERNEL_H

#include <vector>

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