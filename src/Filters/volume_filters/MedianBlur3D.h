// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include <string>
#include "VolumeFilter.h"

// Forward declaration since we only use Volume by reference
class Volume;

/**
 * @brief 3D Median blur filter.
 *
 * Replaces each voxel with the median value of its (kernelSize x kernelSize x kernelSize) neighbourhood.
 * @note kernelSize must be a positive odd integer (e.g., 3, 5).
 */
class MedianBlur3D : public VolumeFilter {
public:
    /**
     * @brief Constructs a 3D median blur filter.
     * @param kernelSize The dimension of the cubic kernel (must be a positive odd integer).
     */
    explicit MedianBlur3D(int kernelSize);

    /**
     * @brief Applies the 3D median blur to the volume in-place.
     * @param volume The volume to modify.
     */
    void apply(Volume& volume) override;

    /**
     * @brief Returns the human-readable name of the filter.
     */
    std::string name() const override { return "MedianBlur3D"; }

    int kernelSize() const { return kernelSize_; }

private:
    int kernelSize_; 
};