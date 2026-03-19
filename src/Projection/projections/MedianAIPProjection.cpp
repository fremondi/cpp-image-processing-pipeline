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

Image MedianAIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);
    const std::size_t sampleCount = static_cast<std::size_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());
    std::array<int, 256> counts = {};

    for (int y = 0; y < volume.height(); ++y) {
        for (int x = 0; x < volume.width(); ++x) {
            for (int c = 0; c < output.channels(); ++c) {
                counts.fill(0);

                for (int z = start; z <= end; ++z) {
                    ++counts[volume.at(x, y, z, c)];
                }

                output.at(x, y, c) = HistogramMedian::findMedianFromHistogram(counts, sampleCount);
            }
        }
    }

    return output;
}
