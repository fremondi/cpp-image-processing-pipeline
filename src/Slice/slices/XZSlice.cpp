#include "XZSlice.h"
#include "../../Volume/Volume.h"

#include <stdexcept>
#include <string>

XZSlice::XZSlice(int y) : y_(y) {
    if (y < 1) {
        throw std::invalid_argument("XZSlice: y must be >= 1 (1-indexed).");
    }
}

Image XZSlice::compute(const Volume& volume) const {
    if (y_ > volume.height()) {
        throw std::out_of_range(
            "XZSlice: y=" + std::to_string(y_) +
            " exceeds volume height=" + std::to_string(volume.height()) + ".");
    }

    const int w     = volume.width();
    const int d     = volume.depth();
    const int ch    = volume.slice(0).channels();
    const int y_idx = y_ - 1;

    Image output(w, d, ch);

    for (int row = 0; row < d; ++row) {
        const int z_idx       = d - 1 - row;  // row 0 = highest z
        const Image& sliceImg = volume.slice(z_idx);
        for (int col = 0; col < w; ++col) {
            for (int c = 0; c < ch; ++c) {
                output.at(col, row, c) = sliceImg.at(col, y_idx, c);
            }
        }
    }
    return output;
}
