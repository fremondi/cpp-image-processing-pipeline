#include "Filters/edge/EdgeDetectionFilter.h"

#include "Image/Image.h"

#include <cassert>
#include <iostream>

namespace {

Image makeCornerEdgeImage() {
    return Image(3, 3, 1, {
        0,   0,   0,
        0, 255, 255,
        0, 255, 255
    });
}

Image makeRobertsImage() {
    return Image(3, 3, 1, {
        0,   0, 0,
        0, 255, 0,
        0,   0, 0
    });
}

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

    assert(image.channels() == 1);
    assert(image.width() == 2);
    assert(image.height() == 2);
    assert(image.at(0, 0, 0) == 180);
}

int main() {
    std::cout << "Running EdgeDetectionFilter tests..." << std::endl;

    testSobelResponse();
    testPrewittResponse();
    testScharrResponse();
    testRobertsCrossResponse();
    testRgbaInputBecomesSingleChannel();

    std::cout << "All EdgeDetectionFilter tests passed." << std::endl;
    return 0;
}
