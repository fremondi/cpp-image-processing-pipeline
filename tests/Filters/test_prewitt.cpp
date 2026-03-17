/**
 * Unit tests for PrewittFilter.
 *
 * Tests are plain C++ executables registered with CTest.
 * Return EXIT_SUCCESS (0) on pass, EXIT_FAILURE (non-zero) on fail.
 */

#include "Image/Image.h"
#include "Filters/2d/edge/prewitt.h"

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
 * After Prewitt, every output pixel should be 0.
 */
static void test_uniformImage_allZero() {
    Image img(10, 10, 1);
    for (int y = 0; y < 10; ++y)
        for (int x = 0; x < 10; ++x)
            img.at(x, y, 0) = 200;

    PrewittFilter{}.apply(img);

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
            img.at(x, y, 0) = 180;
            img.at(x, y, 1) = 90;
            img.at(x, y, 2) = 45;
        }

    PrewittFilter{}.apply(img);

    assert(img.channels() == 1 && "RGB input must produce single-channel output");
    assert(img.width()    == 8 && "width preserved for RGB input");
    assert(img.height()   == 8 && "height preserved for RGB input");

    std::cout << "PASS [2] RGB input auto-converts to greyscale\n";
}

/**
 * A vertical step edge (left half black, right half white).
 * Prewitt Gx kernel responds at the boundary; adaptive normalisation
 * maps the maximum response to 255.
 */
static void test_verticalStepEdge_strongResponse() {
    Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            img.at(x, y, 0) = (x < 10) ? static_cast<unsigned char>(0)
                                        : static_cast<unsigned char>(255);

    PrewittFilter{}.apply(img);

    const unsigned char edgeVal  = img.at(9,  10, 0);
    const unsigned char innerVal = img.at(2,  10, 0);
    assert(edgeVal > innerVal && "boundary pixel must be brighter than flat interior");
    assert(maxPixelValue(img) == 255 && "maximum response must be normalised to 255");

    std::cout << "PASS [3] vertical step edge -> strong response at boundary\n";
}

/**
 * A horizontal step edge (top half black, bottom half white).
 * Prewitt Gy kernel responds at the boundary.
 */
static void test_horizontalStepEdge_strongResponse() {
    Image img(20, 20, 1);
    for (int y = 0; y < 20; ++y)
        for (int x = 0; x < 20; ++x)
            img.at(x, y, 0) = (y < 10) ? static_cast<unsigned char>(0)
                                        : static_cast<unsigned char>(255);

    PrewittFilter{}.apply(img);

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
    Image img(25, 12, 1);
    for (int y = 0; y < 12; ++y)
        for (int x = 0; x < 25; ++x)
            img.at(x, y, 0) = static_cast<unsigned char>(y * 20);

    PrewittFilter{}.apply(img);

    assert(img.width()    == 25 && "width must be preserved");
    assert(img.height()   == 12 && "height must be preserved");
    assert(img.channels() == 1  && "channel count must be preserved");

    std::cout << "PASS [5] non-square greyscale image dimensions preserved\n";
}

/**
 * Prewitt uses equal weights (1,1,1) across all kernel rows/columns,
 * unlike Sobel's (1,2,1). A diagonal step edge should therefore produce
 * a noticeable gradient signal along both axes simultaneously.
 *
 * For a diagonal step (upper-left black, lower-right white), both Gx and
 * Gy should be non-zero near the diagonal, giving a combined magnitude
 * response that exceeds a purely flat region.
 */
static void test_diagonalEdge_nonZeroResponse() {
    const int sz = 20;
    Image img(sz, sz, 1);
    for (int y = 0; y < sz; ++y)
        for (int x = 0; x < sz; ++x)
            img.at(x, y, 0) = (x + y < sz) ? static_cast<unsigned char>(0)
                                            : static_cast<unsigned char>(255);

    PrewittFilter{}.apply(img);

    // Interior of the black region should be near 0
    const unsigned char flat = img.at(2, 2, 0);
    // The diagonal transition region should be non-zero
    const unsigned char diag = img.at(9, 9, 0);

    assert(diag > flat && "diagonal edge must produce a non-zero gradient response");
    std::cout << "PASS [6] diagonal edge produces non-zero response\n";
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
        test_diagonalEdge_nonZeroResponse();
    } catch (const std::exception& e) {
        std::cerr << "EXCEPTION: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    std::cout << "All Prewitt tests passed.\n";
    return EXIT_SUCCESS;
}
