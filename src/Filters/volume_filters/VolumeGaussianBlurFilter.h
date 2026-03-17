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