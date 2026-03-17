#include "Utils/Median.h"
#include "Utils/hist_median.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

static void testCorrectness() {
    // Empty vector
    std::vector<unsigned char> values;
    std::vector<unsigned char> copy = values;
    assert(HistogramMedian::findMedian(values) == 0);
    assert(Median::findMedian(copy) == 0);

    // One element
    values = {42};
    copy = values;
    assert(Median::findMedian(copy) == 42);
    assert(HistogramMedian::findMedian(values) == 42);

    // Odd number of elements
    values = {5, 1, 9, 3, 7};
    copy = values;
    assert(Median::findMedian(copy) == HistogramMedian::findMedian(values));

    // Even number of elements
    values = {8, 4, 1, 6};
    copy = values;
    assert(Median::findMedian(copy) == HistogramMedian::findMedian(values));

    // All equal values and reverse-sorted values
    values = {128, 128, 128, 128};
    copy = values;
    assert(Median::findMedian(copy) == 128);
    assert(HistogramMedian::findMedian(values) == 128);

    values = {255, 0, 254, 1, 253};
    copy = values;
    assert(Median::findMedian(copy) == HistogramMedian::findMedian(values));
}


// helper that forces a copy to isolate quickselect mutability behavior
static unsigned char runQuickSelectMedian(std::vector<unsigned char> input) {
    return Median::findMedian(input);  // modifies input
}

// helper for histogram method; stateless for caller
static unsigned char runHistogramMedian(const std::vector<unsigned char>& input) {
    return HistogramMedian::findMedian(input);
}

static void benchmarkMedians() {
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
        unsigned char qval = 0;
        for (int i = 0; i < rounds; ++i) {
            std::vector<unsigned char> copy = data;
            qval = runQuickSelectMedian(copy);
        }
        auto t1 = std::chrono::high_resolution_clock::now();

        unsigned long long qTime = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

        auto t2 = std::chrono::high_resolution_clock::now();
        unsigned char hval = 0;
        for (int i = 0; i < rounds; ++i) {
            hval = runHistogramMedian(data);
        }
        auto t3 = std::chrono::high_resolution_clock::now();

        unsigned long long hTime = std::chrono::duration_cast<std::chrono::microseconds>(t3 - t2).count();

        std::cout << "n=" << n << "  quickselect=" << qTime << "us";
        std::cout << "  histogram=" << hTime << "us";
        std::cout << "  quick=" << static_cast<int>(qval) << " hist=" << static_cast<int>(hval) << "\n";
    }
}

int main() {
    std::cout << "Running Median compare tests..." << std::endl;
    testCorrectness();
    std::cout << "  [OK] correctness\n";
    benchmarkMedians();
    std::cout << "All median benchmark tests done." << std::endl;
    return 0;
}
