#include "Projection.h"

#include <stdexcept>

Projection::Projection(int zStart, int zEnd)
    : zStart_(zStart), zEnd_(zEnd) {}

int Projection::zStart(const Volume& volume) const {
    if (volume.empty()) {
        throw std::invalid_argument("Projection cannot be applied to an empty volume.");
    }

    if (zStart_ == -1 && zEnd_ == -1) {
        return 0;
    }

    if (zStart_ < 0 || zEnd_ < 0 || zStart_ > zEnd_ || zEnd_ >= volume.depth()) {
        throw std::out_of_range("Projection slab is out of range.");
    }

    return zStart_;
}

int Projection::zEnd(const Volume& volume) const {
    if (volume.empty()) {
        throw std::invalid_argument("Projection cannot be applied to an empty volume.");
    }

    if (zStart_ == -1 && zEnd_ == -1) {
        return volume.depth() - 1;
    }

    if (zStart_ < 0 || zEnd_ < 0 || zStart_ > zEnd_ || zEnd_ >= volume.depth()) {
        throw std::out_of_range("Projection slab is out of range.");
    }

    return zEnd_;
}
