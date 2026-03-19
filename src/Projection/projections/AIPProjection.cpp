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
    std::vector<std::uint32_t> sums(output.size(), 0);

    for (int z = start; z <= end; ++z) {
        const unsigned char* sliceData = volume.slice(z).data();

        AP_OMP_SIMD
        for (std::size_t index = 0; index < sums.size(); ++index) {
            sums[index] += sliceData[index];
        }
    }

    unsigned char* dst = output.data();
    AP_OMP_SIMD
    for (std::size_t index = 0; index < sums.size(); ++index) {
        dst[index] = static_cast<unsigned char>(sums[index] / sampleCount);
    }

    return output;
}
