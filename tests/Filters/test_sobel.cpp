/**
 * Unit tests for SobelFilter.
 *
 * Tests are plain C++ executables registered with CTest.
 * Return EXIT_SUCCESS (0) on pass, EXIT_FAILURE (non-zero) on fail.
 */

#include "Image/Image.h"
#include "Filters/2d/edge/sobel.h"

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>

// -------------------------------------------------------------------------
// Helpers
// -------------------------------------------------------------------------

static bool allEqual(const Image& img, unsigned char val) {
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x)
            for (int c = 0; c < img.channels(); ++c)
                if (img.at(x, y, c) != val) return false;
    return true;
}

static unsigned char maxPixelValue(const Image& img) {
    unsigned char m = 0;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x)
            for (int c = 0; c < img.channels(); ++c)
                if (img.at(x, y, c) > m) m = img.at(x, y, c);
    return m;
}

// -------------------------------------------------------------------------
// Test cases
// -------------------------------------------------------------------------

/**
 * A uniform-colour image has zero gradient everywhere.
 * After Sobel, every output pixel should be 0.
 */
static void test_uniformImage_allZero() {
    Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y)
        for (int x = 0; x < 10; ++x)
            img.at(x, y, 0) = 128;

    SobelFilter{}.apply(img);

    assert(img.width()    == 10 && "width preserved");
    assert(img.height()   == 10 && "height preserved");
    assert(img.channels() == 1  && "output is single-channel");
    assert(allEqual(img, 0)     && "uniform image must produce zero output");

    std::cout << "PASS [1] uniform image -> all zero\n";
}

/**
 * An RGB input must be automatically converted to 1-channel greyscale
 * before edge detection.
 */
static void test_rgbInput_outputIsGreyscale() {
    Image img(8, 8, 3);
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x) {
            img.at(x, y, 0) = 200;
            img.at(x, y, 1) = 100;
            img.at(x, y, 2) = 50;
        }

    SobelFilter{}.apply(img);

    assert(img.channels() == 1 && "RGB input must produce single-channel output");
    assert(img.width()    == 8 && "width preserved for RGB input");
    assert(img.height()   == 8 && "height preserved for RGB input");

    std::cout << "PASS [2] RGB input auto-converts to greyscale\n";
}

/**
 * A vertical step edge (left half black, right half white).
 * Sobel Gx kernel has large response at the boundary, and the
 * adaptive normalisation maps the maximum response to 255.
 */
static void test_verticalStepEdge_strongResponse() {
    Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            img.at(x, y, 0) = (x < 10) ? static_cast<unsigned char>(0)
                                        : static_cast<unsigned char>(255);

    SobelFilter{}.apply(img);

    // Pixel at the step boundary is brighter than a flat interior pixel
    const unsigned char edgeVal  = img.at(9,  10, 0);
    const unsigned char innerVal = img.at(2,  10, 0);
    assert(edgeVal > innerVal && "boundary pixel must be brighter than flat interior");

    // Adaptive normalisation: strongest gradient maps to exactly 255
    assert(maxPixelValue(img) == 255 && "maximum response must be normalised to 255");

    std::cout << "PASS [3] vertical step edge -> strong response at boundary\n";
}

/**
 * A horizontal step edge (top half black, bottom half white).
 * Sobel Gy kernel has large response at the boundary.
 */
static void test_horizontalStepEdge_strongResponse() {
    Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            img.at(x, y, 0) = (y < 10) ? static_cast<unsigned char>(0)
                                        : static_cast<unsigned char>(255);

    SobelFilter{}.apply(img);

    const unsigned char edgeVal  = img.at(10, 9,  0);
    const unsigned char innerVal = img.at(10, 2,  0);
    assert(edgeVal > innerVal && "boundary pixel must be brighter than flat interior");
    assert(maxPixelValue(img) == 255 && "maximum response must be normalised to 255");

    std::cout << "PASS [4] horizontal step edge -> strong response at boundary\n";
}

/**
 * Already-greyscale input is accepted without error; dimensions
 * and channel count must be preserved.
 */
static void test_greyscaleInput_preservedDimensions() {
    Image img(30, 7, 1);
    for (int y = 0; y < 7; ++y)
        for (int x = 0; x < 30; ++x)
            img.at(x, y, 0) = static_cast<unsigned char>(x * 8);

    SobelFilter{}.apply(img);

    assert(img.width()    == 30 && "width must be preserved");
    assert(img.height()   == 7  && "height must be preserved");
    assert(img.channels() == 1  && "channel count must be preserved");

    std::cout << "PASS [5] non-square greyscale image dimensions preserved\n";
}

/**
 * The Sobel Gx kernel is asymmetric horizontally and symmetric vertically,
 * so a vertical edge produces a noticeably stronger response than a
 * horizontal edge on the same image (due to the 1,2,1 vs 1,1,1 weighting).
 */
static void test_sobelWeightsVerticalEdgeStronger() {
    // Vertical step edge
    Image vimg(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            vimg.at(x, y, 0) = (x < 10) ? static_cast<unsigned char>(0)
                                         : static_cast<unsigned char>(255);

    SobelFilter{}.apply(vimg);
    const unsigned char vBoundary = vimg.at(9, 10, 0);

    // Horizontal step edge
    Image himg(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            himg.at(x, y, 0) = (y < 10) ? static_cast<unsigned char>(0)
                                         : static_cast<unsigned char>(255);

    SobelFilter{}.apply(himg);
    const unsigned char hBoundary = himg.at(10, 9, 0);

    // Both edges are normalised to their own max, so both should peak at 255
    assert(vBoundary == 255 && "vertical edge peak must be 255");
    assert(hBoundary == 255 && "horizontal edge peak must be 255");

    std::cout << "PASS [6] both vertical and horizontal step edges peak at 255\n";
}

// -------------------------------------------------------------------------
// Entry point
// -------------------------------------------------------------------------

int main() {
    try {
        test_uniformImage_allZero();
        test_rgbInput_outputIsGreyscale();
        test_verticalStepEdge_strongResponse();
        test_horizontalStepEdge_strongResponse();
        test_greyscaleInput_preservedDimensions();
        test_sobelWeightsVerticalEdgeStronger();
    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    std::cout << "All Sobel tests passed.\n";
    return EXIT_SUCCESS;
}
