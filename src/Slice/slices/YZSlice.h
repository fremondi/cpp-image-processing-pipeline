// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include "../Slices.h"

/**
 * @brief Slices the volume in the y-z plane at a fixed x coordinate (1-indexed).
 *
 * Output image: width = volume.height(), height = volume.depth().
 * Horizontal axis = y (left->right), vertical axis = z (bottom->top, row 0 = max z).
 */
class YZSlice : public Slice {
public:
    explicit YZSlice(int x);

    Image compute(const Volume& volume) const override;
    std::string name() const override { return "YZSlice"; }

private:
    int x_;  ///< fixed x coordinate, 1-indexed
};
