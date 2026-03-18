#pragma once

#include <vector>

/**
 * @brief Deprecated compatibility wrapper around HistogramMedian.
 */
class Median {
public:
    /**
     * @brief Finds the median value in the given array.
     * @param values A vector of unsigned char (pixel intensities).
     * @return unsigned char The median value.
     */
    [[deprecated("Use HistogramMedian::findMedian for 8-bit image and volume data.")]]
    static unsigned char findMedian(std::vector<unsigned char>& values);
};
