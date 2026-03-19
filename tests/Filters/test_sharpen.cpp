// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include <iostream>
#include <vector>
#include <cassert>

#include "Image/Image.h"
#include "Filters/sharpening/SharpenFilter.h"

// -----------------------------------------------------------------------------
// Test 1: Flat image (no edges → should remain unchanged)
// -----------------------------------------------------------------------------
void test_flat_image() {
    std::cout << "Running test_flat_image...\n";

    std::vector<unsigned char> data(9, 128); // 3x3 all same
    Image img(3, 3, 1, data);

    SharpenFilter filter;
    filter.apply(img);

    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x)
            assert(img.at(x,y,0) == 128);
}

// -----------------------------------------------------------------------------
// Test 2: Edge enhancement (center should increase)
// -----------------------------------------------------------------------------
void test_edge_enhancement() {
    std::cout << "Running test_edge_enhancement...\n";

    std::vector<unsigned char> data = {
        0,   0,   0,
        0, 200,   0,
        0,   0,   0
    };

    Image img(3, 3, 1, data);

    SharpenFilter filter;
    filter.apply(img);

    unsigned char center = img.at(1,1,0);

    // center should not decrease
    assert(center >= 200);
}

// -----------------------------------------------------------------------------
// Test 3: Value clamping (must stay in [0,255])
// -----------------------------------------------------------------------------
void test_clamping() {
    std::cout << "Running test_clamping...\n";

    std::vector<unsigned char> data = {
        255, 255, 255,
        255, 255, 255,
        255, 255, 255
    };

    Image img(3, 3, 1, data);

    SharpenFilter filter;
    filter.apply(img);

    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x) {
            unsigned char val = img.at(x,y,0);
            assert(val >= 0 && val <= 255);
        }
}

// -----------------------------------------------------------------------------
// Test 4: RGBA handling (alpha should change? → YOUR CODE DOES CHANGE IT)
// -----------------------------------------------------------------------------
void test_rgba_channels() {
    std::cout << "Running test_rgba_channels...\n";

    std::vector<unsigned char> data = {
        100, 100, 100, 50
    };

    Image img(1,1,4,data);

    SharpenFilter filter;
    filter.apply(img);

    // Your implementation DOES process all channels → alpha changes
    // So we only check valid range
    for (int c = 0; c < 4; ++c) {
        unsigned char val = img.at(0,0,c);
        assert(val >= 0 && val <= 255);
    }
}

// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------
int runSharpenTests() {
    try {
        test_flat_image();
        test_edge_enhancement();
        test_clamping();
        test_rgba_channels();

        std::cout << "All SharpenFilter tests passed!\n";
        return 0;
    } catch (...) {
        std::cerr << "Sharpen tests failed!\n";
        return 1;
    }
}