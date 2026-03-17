#include "YZSlice.h"
#include "../../Volume/Volume.h"

#include <stdexcept>
#include <string>

YZSlice::YZSlice(int x) : x_(x) {
    // The spec uses 1-indexed coordinates, so x=0 is invalid.
    if (x < 1) {
        throw std::invalid_argument("YZSlice: x must be >= 1 (1-indexed).");
    }
}

Image YZSlice::compute(const Volume& volume) const {
    if (x_ > volume.width()) {
        throw std::out_of_range(
            "YZSlice: x=" + std::to_string(x_) +
            " exceeds volume width=" + std::to_string(volume.width()) + ".");
    }

    const int h     = volume.height();
    const int d     = volume.depth();
    const int ch    = volume.slice(0).channels();

    // Convert from 1-indexed (spec) to 0-indexed (internal array access).
    const int x_idx = x_ - 1;

    // Output: horizontal axis = y (0..h-1), vertical axis = z (0..d-1).
    Image output(h, d, ch);

    for (int row = 0; row < d; ++row) {
        // z increases upward in the output image, so the top row (row=0)
        // corresponds to the highest z-slice (z = depth-1).
        const int z_idx       = d - 1 - row;
        const Image& sliceImg = volume.slice(z_idx);
        for (int col = 0; col < h; ++col) {
            for (int c = 0; c < ch; ++c) {
                output.at(col, row, c) = sliceImg.at(x_idx, col, c);
            }
        }
    }
    return output;
}
