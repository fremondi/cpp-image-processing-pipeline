// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/edge/EdgeDetectionFilter.h"

#include "Image/Image.h"

#include <cassert>
#include <iostream>

namespace {

// A simple corner step edge. The centre pixel sits next to strong horizontal
// and vertical changes, which makes it useful for checking Sobel/Prewitt/Scharr.
Image makeCornerEdgeImage() {
    return Image(3, 3, 1, {
        0,   0,   0,
        0, 255, 255,
        0, 255, 255
    });
}

// A compact diagonal feature that produces a predictable Roberts' Cross response.
Image makeRobertsImage() {
    return Image(3, 3, 1, {
        0,   0, 0,
        0, 255, 0,
        0,   0, 0
    });
}

// RGBA input confirms that the filter ignores alpha and still produces a
// single-channel edge image as required by the specification.
Image makeRgbaImage() {
    return Image(2, 2, 4, {
        255, 255, 255,   5,
          0,   0,   0,  50,
          0,   0,   0, 100,
          0,   0,   0, 255
    });
}

}  // namespace

void testSobelResponse() {
    Image image = makeCornerEdgeImage();
    EdgeDetectionFilter filter("Sobel");

    filter.apply(image);

    // Expected value comes from the detector-specific normalisation used in
    // EdgeDetectionFilter::apply().
    assert(image.channels() == 1);
    assert(image.at(1, 1, 0) == 191);
}

void testPrewittResponse() {
    Image image = makeCornerEdgeImage();
    EdgeDetectionFilter filter("Prewitt");

    filter.apply(image);

    assert(image.at(1, 1, 0) == 170);
}

void testScharrResponse() {
    Image image = makeCornerEdgeImage();
    EdgeDetectionFilter filter("Scharr");

    filter.apply(image);

    assert(image.at(1, 1, 0) == 207);
}

void testRobertsCrossResponse() {
    Image image = makeRobertsImage();
    EdgeDetectionFilter filter("RobertsCross");

    filter.apply(image);

    assert(image.at(1, 1, 0) == 180);
}

void testRgbaInputBecomesSingleChannel() {
    Image image = makeRgbaImage();
    EdgeDetectionFilter filter("RobertsCross");

    filter.apply(image);

    // The output should keep the 2D size, drop to one channel, and ignore alpha.
    assert(image.channels() == 1);
    assert(image.width() == 2);
    assert(image.height() == 2);
    assert(image.at(0, 0, 0) == 180);
}

int runEdgeDetectionTests() {
    std::cout << "Running EdgeDetectionFilter tests..." << std::endl;

    testSobelResponse();
    testPrewittResponse();
    testScharrResponse();
    testRobertsCrossResponse();
    testRgbaInputBecomesSingleChannel();

    std::cout << "All EdgeDetectionFilter tests passed." << std::endl;
    return 0;
}
