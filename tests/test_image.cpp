#include <iostream>
#include <cassert>
#include <stdexcept>

#include "../src/Image/Image.h"

void testConstructor() {
    Image img(4,3,3);

    assert(img.width() == 4);
    assert(img.height() == 3);
    assert(img.channels() == 3);
    assert(img.size() == 36);

    std::cout << "Constructor test passed\n";
}

void testPixelAccess() {
    Image img(2,2,1);

    img.at(0,0,0) = 100;
    img.at(1,1,0) = 200;

    assert(img.at(0,0,0) == 100);
    assert(img.at(1,1,0) == 200);

    std::cout << "Pixel access test passed\n";
}

void testOutOfRange() {
    Image img(2,2,1);

    bool caught = false;

    try {
        img.at(5,5,0);
    }
    catch(const std::out_of_range&) {
        caught = true;
    }

    assert(caught);

    std::cout << "Out-of-range test passed\n";
}

void testExtendBoundary() {
    Image img(3,3,1);

    img.at(0,0,0) = 10;
    img.at(2,0,0) = 30;

    // left side extension
    assert(img.getExtended(-1,0,0) == 10);

    // right side extension
    assert(img.getExtended(10,0,0) == 30);

    std::cout << "Extend boundary test passed\n";
}

void testLoadSave() {

    Image img(2,2,1);

    img.at(0,0,0) = 0;
    img.at(1,0,0) = 100;
    img.at(0,1,0) = 150;
    img.at(1,1,0) = 255;

    img.savePNG("test_output.png");

    Image img2 = Image::loadPNG("test_output.png");

    assert(img2.width() == 2);
    assert(img2.height() == 2);

    assert(img2.at(1,1,0) == 255);

    std::cout << "Load/Save test passed\n";
}

int main() {

    std::cout << "Running Image class tests...\n";

    testConstructor();
    testPixelAccess();
    testOutOfRange();
    testExtendBoundary();
    testLoadSave();

    std::cout << "\nAll Image tests passed!\n";

    return 0;
}