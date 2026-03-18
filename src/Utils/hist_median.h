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
