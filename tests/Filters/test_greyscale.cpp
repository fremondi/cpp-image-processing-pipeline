// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Image/Image.h"
#include "Filters/colour_correction/GreyscaleFilter.h"

#include <cassert>
#include <iostream>

/*
    Basic tests for GreyscaleFilter.

    These tests check that:
    - RGB pixels are converted using the expected luminance formula
    - RGB/RGBA inputs become single-channel greyscale images
    - 1-channel greyscale images are left unchanged
*/

// -----------------------------------------------------------------------------
// Test 1: RGB greyscale conversion
// -----------------------------------------------------------------------------
void testGreyscaleRgbConversion() {
    Image img(1, 1, 3);

    // Set one RGB pixel.
    img.at(0, 0, 0) = 100;   // R
    img.at(0, 0, 1) = 150;   // G
    img.at(0, 0, 2) = 200;   // B

    GreyscaleFilter filter;
    filter.apply(img);

    // Expected luminance:
    // grey = 0.2126R + 0.7152G + 0.0722B
    const unsigned char expected = static_cast<unsigned char>(
        0.2126f * 100.0f +
        0.7152f * 150.0f +
        0.0722f * 200.0f
    );

    assert(img.channels() == 1);
    assert(img.at(0, 0, 0) == expected);
}

// -----------------------------------------------------------------------------
// Test 2: multiple pixels are all converted correctly
// -----------------------------------------------------------------------------
void testGreyscaleMultiplePixels() {
    Image img(2, 1, 3);

    // Pixel 0: pure red
    img.at(0, 0, 0) = 255;
    img.at(0, 0, 1) = 0;
    img.at(0, 0, 2) = 0;

    // Pixel 1: pure green
    img.at(1, 0, 0) = 0;
    img.at(1, 0, 1) = 255;
    img.at(1, 0, 2) = 0;

    GreyscaleFilter filter;
    filter.apply(img);

    const unsigned char expected0 =
        static_cast<unsigned char>(0.2126f * 255.0f);

    const unsigned char expected1 =
        static_cast<unsigned char>(0.7152f * 255.0f);

    assert(img.channels() == 1);
    assert(img.at(0, 0, 0) == expected0);
    assert(img.at(1, 0, 0) == expected1);
}

// -----------------------------------------------------------------------------
// Test 3: RGBA input drops alpha and becomes single-channel greyscale
// -----------------------------------------------------------------------------
void testGreyscaleRgbaDropsAlpha() {
    Image img(1, 1, 4);

    img.at(0, 0, 0) = 20;
    img.at(0, 0, 1) = 40;
    img.at(0, 0, 2) = 80;
    img.at(0, 0, 3) = 255;

    GreyscaleFilter filter;
    filter.apply(img);

    const unsigned char expected = static_cast<unsigned char>(
        0.2126f * 20.0f +
        0.7152f * 40.0f +
        0.0722f * 80.0f
    );

    assert(img.channels() == 1);
    assert(img.at(0, 0, 0) == expected);
}

// -----------------------------------------------------------------------------
// Test 4: greyscale images are unchanged
// -----------------------------------------------------------------------------
void testGreyscaleOnSingleChannelImage() {
    Image img(2, 2, 1);

    img.at(0, 0, 0) = 10;
    img.at(1, 0, 0) = 20;
    img.at(0, 1, 0) = 30;
    img.at(1, 1, 0) = 40;

    GreyscaleFilter filter;
    filter.apply(img);

    // Single-channel image should remain unchanged.
    assert(img.at(0, 0, 0) == 10);
    assert(img.at(1, 0, 0) == 20);
    assert(img.at(0, 1, 0) == 30);
    assert(img.at(1, 1, 0) == 40);
}

// -----------------------------------------------------------------------------
int runGreyscaleTests() {
    std::cout << "Running GreyscaleFilter tests..." << std::endl;

    testGreyscaleRgbConversion();
    std::cout << "  [OK] RGB greyscale conversion" << std::endl;

    testGreyscaleMultiplePixels();
    std::cout << "  [OK] multiple pixel conversion" << std::endl;

    testGreyscaleRgbaDropsAlpha();
    std::cout << "  [OK] RGBA conversion drops alpha" << std::endl;

    testGreyscaleOnSingleChannelImage();
    std::cout << "  [OK] single-channel image unchanged" << std::endl;

    std::cout << "All GreyscaleFilter tests passed." << std::endl;
    return 0;
}
