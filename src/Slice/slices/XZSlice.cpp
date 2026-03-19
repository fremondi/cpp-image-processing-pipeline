// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "XZSlice.h"
#include "../../Volume/Volume.h"

#include <cstring>
#include <stdexcept>
#include <string>

XZSlice::XZSlice(int y) : y_(y) {
    // The spec uses 1-indexed coordinates, so y=0 is invalid.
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

    // Convert from 1-indexed (spec) to 0-indexed (internal array access).
    const int y_idx = y_ - 1;

    // Output: horizontal axis = x (0..w-1), vertical axis = z (0..d-1).
    Image output(w, d, ch);

    for (int row = 0; row < d; ++row) {
        // z increases upward in the output image, so the top row (row=0)
        // corresponds to the highest z-slice (z = depth-1).
        const int z_idx = d - 1 - row;

        // The pixels at fixed y_idx across all x form a contiguous block of
        // w*ch bytes in the row-major buffer, so a single memcpy suffices.
        const unsigned char* src = volume.slice(z_idx).data() + y_idx * w * ch;
        unsigned char*       dst = output.data() + row * w * ch;
        std::memcpy(dst, src, static_cast<std::size_t>(w * ch));
    }
    return output;
}
