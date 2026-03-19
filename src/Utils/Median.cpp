// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Median.h"
#include "hist_median.h"

unsigned char Median::findMedian(std::vector<unsigned char>& values) {
    return HistogramMedian::findMedian(values);
}
