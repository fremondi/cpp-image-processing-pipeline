// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Image/Image.h"

#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>
#include <stdexcept>

/*
    Basic test file for the Image class.

    This file keeps all current Image tests in one place.
    It is intentionally simple and uses plain assert() so it can be run
    easily with CTest or directly from the command line.

    Covered behaviour:
    - constructor correctness
    - metadata getters
    - empty / size / greyscale checks
    - pixel read/write through at(...)
    - extend boundary handling through getExtended(...)
    - PNG save and load
*/

// -----------------------------------------------------------------------------
// Test 1: constructor + metadata
// -----------------------------------------------------------------------------
void testConstructorAndMetadata() {
    // Create a 10x20 RGB image.
    Image img(10, 20, 3);

    // Check stored dimensions.
    assert(img.width() == 10);
    assert(img.height() == 20);
    assert(img.channels() == 3);

    // A newly created image should not be empty.
    assert(!img.empty());

    // For an RGB image, total bytes = width * height * channels.
    assert(img.size() == static_cast<std::size_t>(10 * 20 * 3));

    // RGB is not greyscale.
    assert(!img.isGreyscale());
}

// -----------------------------------------------------------------------------
// Test 2: greyscale detection
// -----------------------------------------------------------------------------
void testGreyscaleDetection() {
    Image grey(8, 8, 1);
    Image rgb(8, 8, 3);

    assert(grey.isGreyscale());
    assert(!rgb.isGreyscale());
}

// -----------------------------------------------------------------------------
// Test 3: pixel access with at(...)
// -----------------------------------------------------------------------------
void testPixelAccess() {
    Image img(4, 4, 3);

    // Write to one pixel.
    img.at(2, 1, 0) = 100;   // red
    img.at(2, 1, 1) = 150;   // green
    img.at(2, 1, 2) = 200;   // blue

    // Read the same pixel back.
    assert(img.at(2, 1, 0) == 100);
    assert(img.at(2, 1, 1) == 150);
    assert(img.at(2, 1, 2) == 200);
}

// -----------------------------------------------------------------------------
// Test 4: default initialisation
// New images are expected to start with all bytes = 0.
// -----------------------------------------------------------------------------
void testDefaultInitialisation() {
    Image img(3, 2, 1);

    for (int y = 0; y < img.height(); ++y) {
        for (int x = 0; x < img.width(); ++x) {
            assert(img.at(x, y, 0) == 0);
        }
    }
}

// -----------------------------------------------------------------------------
// Test 5: extend boundary handling
//
// The Image class should support "extend" behaviour at boundaries:
// out-of-range coordinates are clamped to the nearest valid edge pixel.
// -----------------------------------------------------------------------------
void testExtendPadding() {
    Image img(3, 3, 1);

    /*
        Fill the 3x3 image with unique values:

        (0,0)=10   (1,0)=20   (2,0)=30
        (0,1)=40   (1,1)=50   (2,1)=60
        (0,2)=70   (1,2)=80   (2,2)=90
    */
    img.at(0, 0, 0) = 10;
    img.at(1, 0, 0) = 20;
    img.at(2, 0, 0) = 30;

    img.at(0, 1, 0) = 40;
    img.at(1, 1, 0) = 50;
    img.at(2, 1, 0) = 60;

    img.at(0, 2, 0) = 70;
    img.at(1, 2, 0) = 80;
    img.at(2, 2, 0) = 90;

    // In-bounds accesses should return the real pixel.
    assert(img.getExtended(0, 0, 0) == 10);
    assert(img.getExtended(1, 1, 0) == 50);
    assert(img.getExtended(2, 2, 0) == 90);

    // Left of image -> clamp x to 0.
    assert(img.getExtended(-1, 0, 0) == 10);
    assert(img.getExtended(-4, 1, 0) == 40);

    // Right of image -> clamp x to width - 1.
    assert(img.getExtended(3, 0, 0) == 30);
    assert(img.getExtended(99, 2, 0) == 90);

    // Above image -> clamp y to 0.
    assert(img.getExtended(0, -1, 0) == 10);
    assert(img.getExtended(2, -5, 0) == 30);

    // Below image -> clamp y to height - 1.
    assert(img.getExtended(0, 3, 0) == 70);
    assert(img.getExtended(1, 100, 0) == 80);

    // Outside both x and y at once.
    assert(img.getExtended(-1, -1, 0) == 10);
    assert(img.getExtended(3, -1, 0) == 30);
    assert(img.getExtended(-1, 3, 0) == 70);
    assert(img.getExtended(3, 3, 0) == 90);
}

// -----------------------------------------------------------------------------
// Test 6: out-of-range exception handling
//
// Accessing a pixel outside the valid image bounds using at(...)
// should throw a std::out_of_range exception.
// -----------------------------------------------------------------------------
void testOutOfRangeException() {
    Image img(2, 2, 1);

    bool exceptionCaught = false;

    try {
        // Attempt to access a pixel outside the image.
        img.at(5, 5, 0);
    }
    catch (const std::out_of_range&) {
        exceptionCaught = true;
    }

    // The exception should have been thrown.
    assert(exceptionCaught);
}

// -----------------------------------------------------------------------------
// Test 7: raw buffer pointer exists for non-empty images
// -----------------------------------------------------------------------------
void testRawDataAccess() {
    Image img(2, 2, 3);

    unsigned char* ptr = img.data();
    const unsigned char* cptr = img.data();

    assert(ptr != nullptr);
    assert(cptr != nullptr);
}

// -----------------------------------------------------------------------------
// Test 8: save + load PNG
//
// This checks that:
// - savePNG writes a file
// - loadPNG can read it back
// - dimensions/channels are preserved
// - pixel values survive the round-trip
//
// Note:
// This test writes a temporary PNG into the current working directory.
// -----------------------------------------------------------------------------
void testPngSaveLoad() {
    const std::string filename = "test_image_basic_output.png";

    {
        Image img(2, 2, 3);

        img.at(0, 0, 0) = 255;
        img.at(0, 0, 1) = 0;
        img.at(0, 0, 2) = 0;

        img.at(1, 0, 0) = 0;
        img.at(1, 0, 1) = 255;
        img.at(1, 0, 2) = 0;

        img.at(0, 1, 0) = 0;
        img.at(0, 1, 1) = 0;
        img.at(0, 1, 2) = 255;

        img.at(1, 1, 0) = 123;
        img.at(1, 1, 1) = 45;
        img.at(1, 1, 2) = 67;

        img.savePNG(filename);
    }

    assert(std::filesystem::exists(filename));

    Image loaded = Image::loadPNG(filename);

    assert(loaded.width() == 2);
    assert(loaded.height() == 2);
    assert(loaded.channels() == 3);

    assert(loaded.at(1, 1, 0) == 123);
    assert(loaded.at(1, 1, 1) == 45);
    assert(loaded.at(1, 1, 2) == 67);

    std::filesystem::remove(filename);
}

// -----------------------------------------------------------------------------
// Main test runner
// -----------------------------------------------------------------------------
int main() {
    std::cout << "Running Image tests..." << std::endl;

    testConstructorAndMetadata();
    std::cout << "  [OK] constructor and metadata" << std::endl;

    testGreyscaleDetection();
    std::cout << "  [OK] greyscale detection" << std::endl;

    testPixelAccess();
    std::cout << "  [OK] pixel access" << std::endl;

    testDefaultInitialisation();
    std::cout << "  [OK] default initialisation" << std::endl;

    testExtendPadding();
    std::cout << "  [OK] extend boundary handling" << std::endl;

    testOutOfRangeException();
    std::cout << "  [OK] out-of-range exception" << std::endl;

    testRawDataAccess();
    std::cout << "  [OK] raw data access" << std::endl;

    testPngSaveLoad();
    std::cout << "  [OK] PNG save/load" << std::endl;

    std::cout << "All Image tests passed." << std::endl;
    return 0;
}