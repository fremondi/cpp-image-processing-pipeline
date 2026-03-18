#include "Median.h"
#include "hist_median.h"

unsigned char Median::findMedian(std::vector<unsigned char>& values) {
    return HistogramMedian::findMedian(values);
}
