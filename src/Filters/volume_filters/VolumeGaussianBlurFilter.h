// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "VolumeFilter.h"
#include "../../Volume/Volume.h"

#include <string>

/**
 * @brief 3D Gaussian blur filter.
 *
 * Each voxel is replaced by a weighted average of its neighbours
 * using a 3D Gaussian kernel.
 */
class VolumeGaussianBlurFilter : public VolumeFilter {
public:
    /**
     * @param kernelSize Size of the cubic kernel (must be odd)
     * @param sigma Standard deviation of the Gaussian distribution
     */
    VolumeGaussianBlurFilter(int kernelSize, float sigma = 2.0f);

    /**
     * Apply the filter to a 3D volume.
     */
    void apply(Volume& volume) override;

    /**
     * Filter name.
     */
    std::string name() const override;

private:
    int kernelSize_;
    float sigma_;
};