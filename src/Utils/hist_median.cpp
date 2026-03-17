#include "hist_median.h"

unsigned char HistogramMedian::findMedian(const std::vector<unsigned char>& values) {
    // Handles empty input in the same style used elsewhere in the codebase.
    if (values.empty()) {
        return 0;
    }

    // build histogram of 0-255 pixel intensities
    int counts[256] = {0};
    for (unsigned char v : values) {
        counts[v]++;
    }

    int n = static_cast<int>(values.size());
    int target1 = (n - 1) / 2;  // lower median index for even/odd case
    int target2 = n / 2;        // upper median index for even case (same as target1 for odd)

    int cumulative = 0;
    int m1 = 0;
    int m2 = 0;
    bool foundM1 = false;

    // scan histogram until we find median positions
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

    // For odd n, target1 == target2 and m1 == m2. For even n, average the two center values.
    int median = (m1 + m2) / 2;
    return static_cast<unsigned char>(median);
}

