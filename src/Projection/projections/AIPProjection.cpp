// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "AIPProjection.h"
#include "Utils/Simd.h"

#include <cstdint>
#include <vector>

Image AIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);
    const std::uint64_t sampleCount = static_cast<std::uint64_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    const std::size_t voxelBytes = output.size();
    std::vector<std::uint32_t> sums(voxelBytes);
    std::vector<const unsigned char*> sliceData;
    sliceData.reserve(static_cast<std::size_t>(sampleCount));
    sliceData.push_back(volume.slice(start).data());

    AP_OMP_SIMD
    for (std::size_t index = 0; index < voxelBytes; ++index) {
        sums[index] = sliceData[0][index];
    }

    for (int z = start + 1; z <= end; ++z) {
        sliceData.push_back(volume.slice(z).data());
        const unsigned char* currentSlice = sliceData.back();

        AP_OMP_SIMD
        for (std::size_t index = 0; index < voxelBytes; ++index) {
            sums[index] += currentSlice[index];
        }
    }

    unsigned char* dst = output.data();
    AP_OMP_SIMD
    for (std::size_t index = 0; index < voxelBytes; ++index) {
        dst[index] = static_cast<unsigned char>(sums[index] / sampleCount);
    }

    return output;
}
