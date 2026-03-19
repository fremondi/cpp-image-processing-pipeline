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
#include <algorithm>

#include "../../src/Image/Image.h"
#include "../../src/Filters/emboss/EmbossFilter.h"

// -----------------------------------------------------------------------------
// Test 1: Flat grayscale → should become ~128 (offset)
// -----------------------------------------------------------------------------
void test_flat_grayscale() {
    std::cout << "Running test_flat_grayscale...\n";

    std::vector<unsigned char> data(9, 128);
    Image img(3,3,1,data);

    EmbossFilter filter(1.0f, "NW", "HSV");
    filter.apply(img);

    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x) {
            unsigned char val = img.at(x,y,0);
            assert(val >= 100 && val <= 156);
        }
}

// -----------------------------------------------------------------------------
// Test 2: Direction effect (robust version)
// -----------------------------------------------------------------------------
void test_direction_effect() {
    std::cout << "Running test_direction_effect...\n";

    std::vector<unsigned char> data = {
        10, 20, 30,
        10, 20, 30,
        10, 20, 30
    };

    Image img(3,3,1,data);

    EmbossFilter filter(1.0f, "NE", "HSV");
    filter.apply(img);

    // Check that output is NOT constant
    unsigned char minv = 255, maxv = 0;

    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            unsigned char v = img.at(x,y,0);
            minv = std::min(minv, v);
            maxv = std::max(maxv, v);
        }
    }

    // emboss should create contrast
    assert(maxv > minv);
}

// -----------------------------------------------------------------------------
// Test 3: RGB HSV pipeline
// -----------------------------------------------------------------------------
void test_rgb_hsv_pipeline() {
    std::cout << "Running test_rgb_hsv_pipeline...\n";

    std::vector<unsigned char> data = {
        100, 100, 100,
        120, 120, 120,
        140, 140, 140
    };

    Image img(3,1,3,data);

    EmbossFilter filter(1.0f, "NW", "HSV");
    filter.apply(img);

    for (int x = 0; x < 3; ++x) {
        for (int c = 0; c < 3; ++c) {
            unsigned char val = img.at(x,0,c);
            assert(val >= 0 && val <= 255);
        }
    }
}

// -----------------------------------------------------------------------------
// Test 4: RGBA alpha preservation
// -----------------------------------------------------------------------------
void test_rgba_alpha_preservation_emboss() {
    std::cout << "Running test_rgba_alpha_preservation...\n";

    std::vector<unsigned char> data = {
        100, 100, 100, 77
    };

    Image img(1,1,4,data);

    EmbossFilter filter(1.0f, "NW", "HSV");
    filter.apply(img);

    assert(img.at(0,0,3) == 77);
}

// -----------------------------------------------------------------------------
// Test 5: invalid direction
// -----------------------------------------------------------------------------
void test_invalid_direction() {
    std::cout << "Running test_invalid_direction...\n";

    std::vector<unsigned char> data(4,128);
    Image img(2,2,1,data);

    bool thrown = false;

    try {
        EmbossFilter filter(1.0f, "INVALID", "HSV");
        filter.apply(img);
    } catch (...) {
        thrown = true;
    }

    assert(thrown);
}

// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------
int runEmbossTests() {
    try {
        test_flat_grayscale();
        test_direction_effect();
        test_rgb_hsv_pipeline();
        test_rgba_alpha_preservation_emboss();
        test_invalid_direction();

        std::cout << "All EmbossFilter tests passed!\n";
        return 0;
    } catch (...) {
        std::cerr << "Emboss tests failed!\n";
        return 1;
    }
}