// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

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
