// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "Filters/Filter.h"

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