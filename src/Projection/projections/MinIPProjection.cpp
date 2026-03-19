// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "MinIPProjection.h"
#include "Utils/Simd.h"

#include <algorithm>

Image MinIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    unsigned char* dst = output.data();
    const std::size_t voxelBytes = output.size();
    const unsigned char* firstSlice = volume.slice(start).data();

    AP_OMP_SIMD
    for (std::size_t index = 0; index < voxelBytes; ++index) {
        dst[index] = firstSlice[index];
    }

    for (int z = start + 1; z <= end; ++z) {
        const unsigned char* sliceData = volume.slice(z).data();

        AP_OMP_SIMD
        for (std::size_t index = 0; index < voxelBytes; ++index) {
            dst[index] = std::min(dst[index], sliceData[index]);
        }
    }

    return output;
}
