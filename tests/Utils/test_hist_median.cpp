// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Utils/hist_median.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

static void testCorrectness() {
    // Empty vector
    std::vector<unsigned char> values;
    assert(HistogramMedian::findMedian(values) == 0);

    // One element
    values = {42};
    assert(HistogramMedian::findMedian(values) == 42);

    // Odd number of elements
    values = {5, 1, 9, 3, 7};
    assert(HistogramMedian::findMedian(values) == 5);

    // Even number of elements
    values = {8, 4, 1, 6};
    assert(HistogramMedian::findMedian(values) == 5);

    // All equal values and reverse ranged values
    values = {128, 128, 128, 128};
    assert(HistogramMedian::findMedian(values) == 128);

    values = {255, 0, 254, 1, 253};
    assert(HistogramMedian::findMedian(values) == 253);
}

static unsigned char runHistogramMedian(const std::vector<unsigned char>& input) {
    return HistogramMedian::findMedian(input);
}

static void benchmarkHistogramMedian() {
    std::mt19937 rng(12345);
    std::uniform_int_distribution<int> dist(0, 255);

    std::vector<int> sizes = {1000, 10000, 100000, 300000};

    for (int n : sizes) {
        std::vector<unsigned char> data;
        data.reserve(n);
        for (int i = 0; i < n; ++i) {
            data.push_back(static_cast<unsigned char>(dist(rng)));
        }

        const int rounds = 30;

        auto t0 = std::chrono::high_resolution_clock::now();
        unsigned char hval = 0;
        for (int i = 0; i < rounds; ++i) {
            hval = runHistogramMedian(data);
        }
        auto t1 = std::chrono::high_resolution_clock::now();

        unsigned long long hTime = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        std::cout << "n=" << n << "  histogram=" << hTime << "us";
        std::cout << "  median=" << static_cast<int>(hval) << "\n";
    }
}

int main() {
    std::cout << "Running histogram median tests..." << std::endl;
    testCorrectness();
    std::cout << "  [OK] correctness\n";
    benchmarkHistogramMedian();
    std::cout << "All histogram median tests done." << std::endl;
    return 0;
}
