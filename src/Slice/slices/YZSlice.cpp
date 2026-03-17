#include "YZSlice.h"
#include "../../Volume/Volume.h"

#include <stdexcept>
#include <string>

YZSlice::YZSlice(int x) : x_(x) {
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
    const int x_idx = x_ - 1;

    Image output(h, d, ch);

    for (int row = 0; row < d; ++row) {
        const int z_idx       = d - 1 - row;  // row 0 = highest z
        const Image& sliceImg = volume.slice(z_idx);
        for (int col = 0; col < h; ++col) {
            for (int c = 0; c < ch; ++c) {
                output.at(col, row, c) = sliceImg.at(x_idx, col, c);
            }
        }
    }
    return output;
}
