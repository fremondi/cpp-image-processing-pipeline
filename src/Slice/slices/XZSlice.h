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
 * @brief Slices the volume in the x-z plane at a fixed y coordinate (1-indexed).
 *
 * Output image: width = volume.width(), height = volume.depth().
 * Horizontal axis = x (left->right), vertical axis = z (bottom->top, row 0 = max z).
 */
class XZSlice : public Slice {
public:
    explicit XZSlice(int y);

    Image compute(const Volume& volume) const override;
    std::string name() const override { return "XZSlice"; }

private:
    int y_;  ///< fixed y coordinate, 1-indexed
};
