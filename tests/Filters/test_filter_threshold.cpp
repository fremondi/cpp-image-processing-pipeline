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
#include "Filters/colour_correction/ThresholdFilter.h"

void test_grayscale_thresholding() {
    std::cout << "Running test_grayscale_thresholding...\n";
    std::vector<unsigned char> data = {100, 128, 200};
    Image img(3, 1, 1, data); 

    ThresholdFilter filter(128); 
    filter.apply(img);

    assert(img.at(0, 0, 0) == 0);
    assert(img.at(1, 0, 0) == 255);
    assert(img.at(2, 0, 0) == 255);
}

void test_rgb_hsv_thresholding() {
    std::cout << "Running test_rgb_hsv_thresholding...\n";
    std::vector<unsigned char> data = {
        50, 149, 100, // Max intensity is 149 -> below threshold
        200, 50, 50   // Max intensity is 200 -> above threshold
    };
    Image img(2, 1, 3, data); 

    ThresholdFilter filter(150, "HSV");
    filter.apply(img);

    assert(img.at(0, 0, 0) == 0);
    assert(img.at(0, 0, 1) == 0);
    assert(img.at(0, 0, 2) == 0);

    assert(img.at(1, 0, 0) == 255);
    assert(img.at(1, 0, 1) == 255);
    assert(img.at(1, 0, 2) == 255);
}

void test_rgb_hsv_thresholding_equal_to_threshold() {
    std::cout << "Running test_rgb_hsv_thresholding_equal_to_threshold...\n";
    std::vector<unsigned char> data = {
        150, 20, 20
    };
    Image img(1, 1, 3, data);

    ThresholdFilter filter(150, "HSV");
    filter.apply(img);

    assert(img.at(0, 0, 0) == 255);
    assert(img.at(0, 0, 1) == 255);
    assert(img.at(0, 0, 2) == 255);
}

void test_rgb_hsl_thresholding() {
    std::cout << "Running test_rgb_hsl_thresholding...\n";
    std::vector<unsigned char> data = {
        50, 149, 100, // Lightness (149+50)/2 = 99 -> below threshold
        10, 200, 100  // Lightness (200+10)/2 = 105 -> above threshold
    };
    Image img(2, 1, 3, data); 

    ThresholdFilter filter(100, "HSL");
    filter.apply(img);

    assert(img.at(0, 0, 0) == 0);
    assert(img.at(1, 0, 0) == 255);
}

void test_rgb_hsl_thresholding_equal_to_threshold() {
    std::cout << "Running test_rgb_hsl_thresholding_equal_to_threshold...\n";
    std::vector<unsigned char> data = {
        50, 150, 100 // Lightness (150+50)/2 = 100 -> equal to threshold
    };
    Image img(1, 1, 3, data);

    ThresholdFilter filter(100, "HSL");
    filter.apply(img);

    assert(img.at(0, 0, 0) == 255);
    assert(img.at(0, 0, 1) == 255);
    assert(img.at(0, 0, 2) == 255);
}

void test_rgba_alpha_preservation_threshold() {
    std::cout << "Running test_rgba_alpha_preservation...\n";
    std::vector<unsigned char> data = {100, 150, 200, 123}; // Alpha is 123
    Image img(1, 1, 4, data); 

    ThresholdFilter filter(100, "HSV");
    filter.apply(img);

    assert(img.at(0, 0, 0) == 255); // R
    assert(img.at(0, 0, 3) == 123); // A (Must remain untouched)
}

int runThresholdTests() {
    try {
        test_grayscale_thresholding();
        test_rgb_hsv_thresholding();
        test_rgb_hsv_thresholding_equal_to_threshold();
        test_rgb_hsl_thresholding();
        test_rgb_hsl_thresholding_equal_to_threshold();
        test_rgba_alpha_preservation_threshold();
        
        std::cout << "All ThresholdFilter tests passed successfully!\n";
        return 0; 
    } catch (const std::exception& e) {
        std::cerr << "Uncaught exception in tests: " << e.what() << "\n";
        return 1; 
    }
}
