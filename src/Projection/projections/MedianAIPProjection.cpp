// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "MedianAIPProjection.h"

#include "Utils/hist_median.h"

#include <array>
#include <vector>

Image MedianAIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);
    const std::size_t sampleCount = static_cast<std::size_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    std::array<int, 256> counts = {};
    std::vector<const unsigned char*> sliceData;
    sliceData.reserve(sampleCount);

    for (int z = start; z <= end; ++z) {
        sliceData.push_back(volume.slice(z).data());
    }

    unsigned char* dst = output.data();
    const std::size_t voxelBytes = output.size();

    for (std::size_t index = 0; index < voxelBytes; ++index) {
        counts.fill(0);

        // Reuse the same byte offset across every slice so we avoid repeated
        // coordinate validation and index recomputation in Volume::at().
        for (const unsigned char* slice : sliceData) {
            ++counts[slice[index]];
        }

        dst[index] = HistogramMedian::findMedianFromHistogram(counts, sampleCount);
    }

    return output;
}
