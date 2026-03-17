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
    - sliceXZ and sliceYZ extraction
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
// Test 4: sliceXZ extraction
// -----------------------------------------------------------------------------
void testSliceXZ() {

    Image img1(2,2,1);
    Image img2(2,2,1);

    img1.at(0,1,0) = 10;
    img2.at(0,1,0) = 20;

    Volume vol({img1,img2});

    Image xz = vol.sliceXZ(1);

    assert(xz.width() == 2);
    assert(xz.height() == 2);

    assert(xz.at(0,0,0) == 10);
    assert(xz.at(0,1,0) == 20);
}

// -----------------------------------------------------------------------------
// Test 5: sliceYZ extraction
// -----------------------------------------------------------------------------
void testSliceYZ() {

    Image img1(2,2,1);
    Image img2(2,2,1);

    img1.at(1,0,0) = 30;
    img2.at(1,0,0) = 40;

    Volume vol({img1,img2});

    Image yz = vol.sliceYZ(1);

    assert(yz.width() == 2);
    assert(yz.height() == 2);

    assert(yz.at(0,0,0) == 30);
    assert(yz.at(0,1,0) == 40);
}

// -----------------------------------------------------------------------------
// Test 6: out-of-range exceptions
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

    testSliceXZ();
    std::cout << "  [OK] sliceXZ extraction" << std::endl;

    testSliceYZ();
    std::cout << "  [OK] sliceYZ extraction" << std::endl;

    testOutOfRangeException();
    std::cout << "  [OK] out-of-range exception" << std::endl;

    std::cout << "All Volume tests passed." << std::endl;

    return 0;
}