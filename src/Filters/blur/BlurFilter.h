#pragma once

#include "../../Filter.h" // Jump up to src/Filters/

/**
 * @brief Abstract base for all blur filters (Gaussian, Box, Median).
 */
class BlurFilter : public Filter {
public:
    int kernelSize() const { return kernelSize_; }

protected:
    explicit BlurFilter(int kernelSize) : kernelSize_(kernelSize) {}

private:
    int kernelSize_;
};