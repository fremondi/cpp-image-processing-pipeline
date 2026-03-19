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
#include "../Image/Image.h"

class Volume;

/**
 * @brief Abstract base class for all 3D volume slicing operations.
 *
 * Follows the Strategy pattern: each concrete subclass implements one
 * cross-sectional plane (XZ or YZ), and can be swapped at runtime.
 *
 * Coordinate convention (1-indexed, from the project spec):
 *  - The constant passed to the constructor is 1-indexed (first valid value = 1).
 *  - z increases upward in the output image, so row 0 of the PNG = highest z value.
 *  - Lower-left of the output image = coordinate (1, 1).
 *  - Upper-right = (max_horiz, max_z).
 */
class Slice {
public:
    virtual ~Slice() = default;

    virtual Image compute(const Volume& volume) const = 0;
    virtual std::string name() const = 0;

    Slice(const Slice&)            = delete;
    Slice& operator=(const Slice&) = delete;

protected:
    Slice() = default;
};
