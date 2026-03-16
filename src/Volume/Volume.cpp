#pragma once

#include <vector>
#include <string>
#include "Image.h"

/**
 * @brief 3D volume container built from a stack of 2D images.
 *
 * Responsibilities:
 *  - Store a collection of Image slices
 *  - Represent a 3D dataset (x, y, z)
 *  - Provide access to slices and voxels
 *  - Support slicing operations (x-z and y-z planes)
 *
 * Design choice:
 *  - The volume internally stores a vector of Image objects.
 *  - Each image corresponds to one z-layer in the volume.
 *
 * Coordinate convention:
 *  - x = horizontal coordinate
 *  - y = vertical coordinate
 *  - z = slice index
 *
 * Indices start from 0 internally.
 */
class Volume {
public:

    /**
     * @brief Default constructor.
     */
    Volume() = default;

    /**
     * @brief Construct a volume from a set of images.
     *
     * @param slices Vector of image slices forming the volume.
     *
     * @throws std::invalid_argument if slices have inconsistent dimensions.
     */
    explicit Volume(std::vector<Image> slices);

    // ---------------------------------------------------------------------
    // Metadata
    // ---------------------------------------------------------------------

    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }
    int depth() const noexcept { return depth_; }

    bool empty() const noexcept { return slices_.empty(); }

    // ---------------------------------------------------------------------
    // Slice access
    // ---------------------------------------------------------------------

    /**
     * @brief Access slice at given z coordinate.
     */
    Image& slice(int z);

    /**
     * @brief Read-only access to slice.
     */
    const Image& slice(int z) const;

    // ---------------------------------------------------------------------
    // Voxel access
    // ---------------------------------------------------------------------

    /**
     * @brief Access voxel value at (x,y,z).
     */
    unsigned char& at(int x, int y, int z, int c);

    const unsigned char& at(int x, int y, int z, int c) const;

    // ---------------------------------------------------------------------
    // Slicing operations
    // ---------------------------------------------------------------------

    /**
     * @brief Extract an x-z plane for a given y coordinate.
     *
     * Output image:
     *   width  = volume width
     *   height = volume depth
     */
    Image sliceXZ(int y) const;

    /**
     * @brief Extract a y-z plane for a given x coordinate.
     */
    Image sliceYZ(int x) const;

private:

    void validateSliceIndex(int z) const;

private:

    int width_ = 0;
    int height_ = 0;
    int depth_ = 0;

    std::vector<Image> slices_;
};