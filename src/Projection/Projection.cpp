// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Projection.h"

#include <stdexcept>

Projection::Projection(int zStart, int zEnd)
    : zStart_(zStart), zEnd_(zEnd) {}

std::pair<int, int> Projection::slabBounds(const Volume& volume) const {
    if (volume.empty()) {
        throw std::invalid_argument("Projection cannot be applied to an empty volume.");
    }

    if (zStart_ == -1 && zEnd_ == -1) {
        return {0, volume.depth() - 1};
    }

    if (zStart_ < 0 || zEnd_ < 0 || zStart_ > zEnd_ || zEnd_ >= volume.depth()) {
        throw std::out_of_range("Projection slab is out of range.");
    }

    return {zStart_, zEnd_};
}
