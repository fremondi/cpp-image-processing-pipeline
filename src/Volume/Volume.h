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
#include <vector>

#include "../Image/Image.h"

/**
 * @brief 3D volume container built from a stack of 2D images.
 *
 * Responsibilities:
 *  - Store a collection of Image slices
 *  - Represent a 3D dataset (x, y, z)
 *  - Provide access to slices and voxels
 *  - Support slicing operations (x-z and y-z planes)
 */
class Volume {
public:
    Volume() = default;
    explicit Volume(std::vector<Image> slices);

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    int depth() const noexcept { return depth_; }

    bool empty() const noexcept { return slices_.empty(); }

    Image& slice(int z);
    const Image& slice(int z) const;

    unsigned char& at(int x, int y, int z, int c);
    const unsigned char& at(int x, int y, int z, int c) const;

    Image sliceXZ(int y) const;
    Image sliceYZ(int x) const;

private:
    void validateSliceIndex(int z) const;

    int width_ = 0;
    int height_ = 0;
    int depth_ = 0;
    std::vector<Image> slices_;
};
