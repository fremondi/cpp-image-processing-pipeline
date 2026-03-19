// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Volume.h"

#include <stdexcept>
#include <utility>

Volume::Volume(std::vector<Image> slices)
    : slices_(std::move(slices)) {
    if (slices_.empty()) {
        throw std::invalid_argument("Volume cannot be constructed from empty slices.");
    }

    width_ = slices_[0].width();
    height_ = slices_[0].height();
    depth_ = static_cast<int>(slices_.size());

    for (const auto& img : slices_) {
        if (img.width() != width_ || img.height() != height_) {
            throw std::invalid_argument("All slices must have identical dimensions.");
        }
    }
}

Image& Volume::slice(int z) {
    validateSliceIndex(z);
    return slices_[z];
}

const Image& Volume::slice(int z) const {
    validateSliceIndex(z);
    return slices_[z];
}

void Volume::validateSliceIndex(int z) const {
    if (z < 0 || z >= depth_) {
        throw std::out_of_range("Slice index out of range.");
    }
}

unsigned char& Volume::at(int x, int y, int z, int c) {
    validateSliceIndex(z);
    return slices_[z].at(x, y, c);
}

const unsigned char& Volume::at(int x, int y, int z, int c) const {
    validateSliceIndex(z);
    return slices_[z].at(x, y, c);
}