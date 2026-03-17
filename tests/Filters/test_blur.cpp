#include <iostream>
#include <vector>
#include <cassert>
#include <cmath>

#include "../../src/Image/Image.h"
#include "../../src/Filters/blur/BoxBlurFilter.h"
#include "../../src/Filters/blur/GaussianBlurFilter.h"
#include "../../src/Filters/blur/MedianBlurFilter.h"


// generate a simple 3x3 test image with a known pattern for testing
Image createTestImage() {
    std::vector<unsigned char> data = {
        10,  20,  30,
        40,  255, 60,   // Center is an outlier (255)
        70,  80,  90
    };
    // 3 width, 3 height, 1 channel (Greyscale)
    return Image(3, 3, 1, data);
}

void testBoxBlur() {
    std::cout << "Running BoxBlur test... ";
    Image img = createTestImage();
    
    BoxBlurFilter boxFilter(3);
    boxFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 73
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 73 && "BoxBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

void testMedianBlur() {
    std::cout << "Running MedianBlur test... ";
    Image img = createTestImage();
    
    MedianBlurFilter medianFilter(3);
    medianFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 60 (the median of the 9 pixels)
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 60 && "MedianBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

void testGaussianBlur() {
    std::cout << "Running GaussianBlur test... ";
    Image img = createTestImage();
    
    // 3x3 kernel, standard deviation = 1.0f
    GaussianBlurFilter gaussianFilter(3, 1.0f);
    gaussianFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 92 (the weighted sum of the 9 pixels)
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 92 && "GaussianBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

// This test specifically checks the edge extension logic by verifying the value of a corner pixel after applying a box blur.
void testEdgeExtension() {
    std::cout << "Running Edge Extension test... ";
    Image img = createTestImage();
    
    BoxBlurFilter boxFilter(3);
    boxFilter.apply(img);

    // Test the top-left corner pixel (0, 0)
    // According to the Extend strategy, the surrounding 9 pixels should be:
    // 10, 10, 20
    // 10, 10, 20
    // 40, 40, 255
    // Sum = 415, Average = 415 / 9 = 46.11 -> 46
    unsigned char topLeftPixel = img.at(0, 0, 0);
    assert(topLeftPixel == 46 && "Edge extension logic failed at (0,0)!");
    
    std::cout << "PASS!" << std::endl;
}

int runBlurTests() {
    std::cout << "=== Starting Blur Filter Tests ===" << std::endl;
    
    testBoxBlur();
    testMedianBlur();
    testGaussianBlur();
    testEdgeExtension();
    
    std::cout << "=== All Tests Passed Successfully! ===" << std::endl;
    return 0;
}