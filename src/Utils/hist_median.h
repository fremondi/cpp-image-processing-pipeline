#pragma once

#include <vector>

/**
 * @brief Utility functions for histogram-based median calculation for unsigned char.
 *
 * This class avoids std::sort/nth_element and is ideal for bounded-range data (0-255).
 */
class HistogramMedian {
public:
    static unsigned char findMedian(const std::vector<unsigned char>& values);
};
