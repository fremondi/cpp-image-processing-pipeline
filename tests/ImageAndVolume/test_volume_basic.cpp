// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Volume/Volume.h"
#include "Image/Image.h"

#include <cassert>
#include <iostream>
#include <vector>
#include <stdexcept>

/*
    Basic test file for the Volume class.

    Covered behaviour:
    - constructor correctness
    - metadata getters
    - slice access
    - voxel access

    - exception handling
*/

// -----------------------------------------------------------------------------
// Test 1: constructor + metadata
// -----------------------------------------------------------------------------
void testConstructorAndMetadata() {

    Image img1(4, 3, 1);
    Image img2(4, 3, 1);
    Image img3(4, 3, 1);

    std::vector<Image> slices = {img1, img2, img3};

    Volume vol(slices);

    assert(vol.width() == 4);
    assert(vol.height() == 3);
    assert(vol.depth() == 3);

    assert(!vol.empty());
}

// -----------------------------------------------------------------------------
// Test 2: slice access
// -----------------------------------------------------------------------------
void testSliceAccess() {

    Image img1(2,2,1);
    Image img2(2,2,1);

    img1.at(0,0,0) = 10;
    img2.at(0,0,0) = 20;

    Volume vol({img1,img2});

    assert(vol.slice(0).at(0,0,0) == 10);
    assert(vol.slice(1).at(0,0,0) == 20);
}

// -----------------------------------------------------------------------------
// Test 3: voxel access
// -----------------------------------------------------------------------------
void testVoxelAccess() {

    Image img1(3,3,1);
    Image img2(3,3,1);

    Volume vol({img1,img2});

    vol.at(1,1,0,0) = 100;
    vol.at(2,2,1,0) = 200;

    assert(vol.at(1,1,0,0) == 100);
    assert(vol.at(2,2,1,0) == 200);
}

// -----------------------------------------------------------------------------
// Test 4: out-of-range exceptions
// -----------------------------------------------------------------------------
void testOutOfRangeException() {

    Image img(2,2,1);
    Volume vol({img});

    bool exceptionCaught = false;

    try {
        vol.slice(5);
    }
    catch (const std::out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);
}

// -----------------------------------------------------------------------------
// Main runner
// -----------------------------------------------------------------------------
int testVolume() {

    std::cout << "Running Volume tests..." << std::endl;

    testConstructorAndMetadata();
    std::cout << "  [OK] constructor and metadata" << std::endl;

    testSliceAccess();
    std::cout << "  [OK] slice access" << std::endl;

    testVoxelAccess();
    std::cout << "  [OK] voxel access" << std::endl;

    testOutOfRangeException();
    std::cout << "  [OK] out-of-range exception" << std::endl;

    std::cout << "All Volume tests passed." << std::endl;

    return 0;
}