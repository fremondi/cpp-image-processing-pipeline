#include "Volume.h"

#include <stdexcept>

// -----------------------------------------------------------------------------
// Constructors
// -----------------------------------------------------------------------------

Volume::Volume(std::vector<Image> slices)
    : slices_(std::move(slices)) {

    if (slices_.empty()) {
        throw std::invalid_argument("Volume cannot be constructed from empty slices.");
    }

    width_ = slices_[0].width();
    height_ = slices_[0].height();
    depth_ = static_cast<int>(slices_.size());

    // Validate that all slices have same dimensions
    for (const auto& img : slices_) {
        if (img.width() != width_ || img.height() != height_) {
            throw std::invalid_argument("All slices must have identical dimensions.");
        }
    }
}

// -----------------------------------------------------------------------------
// Slice access
// -----------------------------------------------------------------------------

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

// -----------------------------------------------------------------------------
// Voxel access
// -----------------------------------------------------------------------------

unsigned char& Volume::at(int x, int y, int z, int c) {
    validateSliceIndex(z);
    return slices_[z].at(x, y, c);
}

const unsigned char& Volume::at(int x, int y, int z, int c) const {
    validateSliceIndex(z);
    return slices_[z].at(x, y, c);
}

// -----------------------------------------------------------------------------
// Slice extraction
// -----------------------------------------------------------------------------

Image Volume::sliceXZ(int y) const {

    if (y < 0 || y >= height_) {
        throw std::out_of_range("Y coordinate out of range.");
    }

    Image output(width_, depth_, slices_[0].channels());

    for (int z = 0; z < depth_; ++z) {
        for (int x = 0; x < width_; ++x) {

            for (int c = 0; c < slices_[z].channels(); ++c) {
                output.at(x, z, c) = slices_[z].at(x, y, c);
            }

        }
    }

    return output;
}

Image Volume::sliceYZ(int x) const {

    if (x < 0 || x >= width_) {
        throw std::out_of_range("X coordinate out of range.");
    }

    Image output(height_, depth_, slices_[0].channels());

    for (int z = 0; z < depth_; ++z) {
        for (int y = 0; y < height_; ++y) {

            for (int c = 0; c < slices_[z].channels(); ++c) {
                output.at(y, z, c) = slices_[z].at(x, y, c);
            }

        }
    }

    return output;
}