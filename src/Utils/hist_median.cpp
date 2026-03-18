#include "hist_median.h"

unsigned char HistogramMedian::findMedian(const std::vector<unsigned char>& values) {
    // Handles empty input in the same style used elsewhere in the codebase.
    if (values.empty()) {
        return 0;
    }

    // Build the histogram once, then delegate the median scan logic to the
    // histogram overload so callers that already have counts can reuse it.
    std::array<int, 256> counts = {};
    for (unsigned char v : values) {
        ++counts[v];
    }

    return findMedianFromHistogram(counts, values.size());
}

unsigned char HistogramMedian::findMedianFromHistogram(const std::array<int, 256>& counts,
                                                       std::size_t sampleCount) {
    if (sampleCount == 0) {
        return 0;
    }

    const std::size_t target1 = (sampleCount - 1) / 2;  // lower median index for even/odd case
    const std::size_t target2 = sampleCount / 2;        // upper median index for even case

    std::size_t cumulative = 0;
    int m1 = 0;
    int m2 = 0;
    bool foundM1 = false;

    // Scan histogram until we find median positions.
    for (int value = 0; value < 256; ++value) {
        cumulative += counts[value];
        if (!foundM1 && cumulative > target1) {
            m1 = value;
            foundM1 = true;
        }
        if (cumulative > target2) {
            m2 = value;
            break;
        }
    }

    // For odd n, target1 == target2 and m1 == m2. For even n, this averages the
    // two center values using integer division, so .5 results are truncated.
    int median = (m1 + m2) / 2;
    return static_cast<unsigned char>(median);
}
