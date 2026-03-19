// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include <array>
#include <cstddef>
#include <vector>

/**
 * @brief Utility functions for histogram-based median calculation for unsigned char.
 *
 * This class is ideal for bounded-range data (0-255).
 */
class HistogramMedian {
public:
    static unsigned char findMedian(const std::vector<unsigned char>& values);
    static unsigned char findMedianFromHistogram(const std::array<int, 256>& counts,
                                                 std::size_t sampleCount);
};
