// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/colour_correction/BrightnessFilter.h"
#include "Image/Image.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

/*
    Verify that a positive manual brightness offset is applied to every
    channel in the image.
*/
void testManualBrightnessIncrease()
{
    std::vector<unsigned char> data = {
        10, 20, 30,
        40, 50, 60
    };

    Image image(2, 1, 3, data);
    BrightnessFilter filter(15);

    filter.apply(image);

    assert(image.at(0, 0, 0) == 25);
    assert(image.at(0, 0, 1) == 35);
    assert(image.at(0, 0, 2) == 45);
    assert(image.at(1, 0, 0) == 55);
    assert(image.at(1, 0, 1) == 65);
    assert(image.at(1, 0, 2) == 75);
}

/*
    Verify that the filter clamps values into the valid byte range when a
    manual offset would otherwise overflow or underflow.
*/
void testManualBrightnessClamping()
{
    std::vector<unsigned char> data = {
        250, 5
    };

    Image image(2, 1, 1, data);
    BrightnessFilter filter(20);

    filter.apply(image);

    assert(image.at(0, 0, 0) == 255);
    assert(image.at(1, 0, 0) == 25);
}

/*
    Verify that automatic mode shifts the global average intensity toward 128.
*/
void testAutomaticBrightnessMode()
{
    std::vector<unsigned char> data = {
        50, 70,
        90, 110
    };

    Image image(2, 2, 1, data);
    BrightnessFilter filter;

    filter.apply(image);

    assert(image.at(0, 0, 0) == 98);
    assert(image.at(1, 0, 0) == 118);
    assert(image.at(0, 1, 0) == 138);
    assert(image.at(1, 1, 0) == 158);
}

/*
    Verify that invalid manual offsets are rejected at construction time.
*/
void testInvalidBrightnessOffset()
{
    bool exceptionThrown = false;

    try {
        BrightnessFilter filter(300);
        (void)filter;
    } catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);
}

int runBrightnessTests()
{
    std::cout << "Running BrightnessFilter tests..." << std::endl;

    testManualBrightnessIncrease();
    std::cout << "  [OK] manual brightness increase" << std::endl;

    testManualBrightnessClamping();
    std::cout << "  [OK] manual brightness clamping" << std::endl;

    testAutomaticBrightnessMode();
    std::cout << "  [OK] automatic brightness mode" << std::endl;

    testInvalidBrightnessOffset();
    std::cout << "  [OK] invalid offset validation" << std::endl;

    std::cout << "All BrightnessFilter tests passed." << std::endl;
    return 0;
}
