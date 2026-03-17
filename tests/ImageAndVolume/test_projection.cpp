#include "Projection/projections/AIPProjection.h"
#include "Projection/projections/MIPProjection.h"
#include "Projection/projections/MinIPProjection.h"
#include "Volume/Volume.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

Volume makeTestVolume() {
    Image img1(2, 2, 1);
    Image img2(2, 2, 1);
    Image img3(2, 2, 1);

    img1.at(0, 0, 0) = 10;
    img1.at(1, 0, 0) = 40;
    img1.at(0, 1, 0) = 70;
    img1.at(1, 1, 0) = 5;

    img2.at(0, 0, 0) = 20;
    img2.at(1, 0, 0) = 30;
    img2.at(0, 1, 0) = 60;
    img2.at(1, 1, 0) = 15;

    img3.at(0, 0, 0) = 5;
    img3.at(1, 0, 0) = 50;
    img3.at(0, 1, 0) = 80;
    img3.at(1, 1, 0) = 25;

    return Volume({img1, img2, img3});
}

}  // namespace

// -----------------------------------------------------------------------------
// Test 1: maximum intensity projection over the whole volume
// -----------------------------------------------------------------------------
void testMIPWholeVolume() {
    Volume volume = makeTestVolume();
    MIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.width() == 2);
    assert(output.height() == 2);
    assert(output.channels() == 1);

    assert(output.at(0, 0, 0) == 20);
    assert(output.at(1, 0, 0) == 50);
    assert(output.at(0, 1, 0) == 80);
    assert(output.at(1, 1, 0) == 25);
}

// -----------------------------------------------------------------------------
// Test 2: minimum intensity projection over the whole volume
// -----------------------------------------------------------------------------
void testMinIPWholeVolume() {
    Volume volume = makeTestVolume();
    MinIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.at(0, 0, 0) == 5);
    assert(output.at(1, 0, 0) == 30);
    assert(output.at(0, 1, 0) == 60);
    assert(output.at(1, 1, 0) == 5);
}

// -----------------------------------------------------------------------------
// Test 3: average intensity projection over the whole volume
// -----------------------------------------------------------------------------
void testAIPWholeVolume() {
    Volume volume = makeTestVolume();
    AIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.at(0, 0, 0) == 11);
    assert(output.at(1, 0, 0) == 40);
    assert(output.at(0, 1, 0) == 70);
    assert(output.at(1, 1, 0) == 15);
}

// -----------------------------------------------------------------------------
// Test 4: projection over a slab only
// -----------------------------------------------------------------------------
void testProjectionSlab() {
    Volume volume = makeTestVolume();
    MIPProjection projection(1, 2);

    Image output = projection.apply(volume);

    assert(output.at(0, 0, 0) == 20);
    assert(output.at(1, 0, 0) == 50);
    assert(output.at(0, 1, 0) == 80);
    assert(output.at(1, 1, 0) == 25);

    AIPProjection averageProjection(1, 2);
    Image averageOutput = averageProjection.apply(volume);

    assert(averageOutput.at(0, 0, 0) == 12);
    assert(averageOutput.at(1, 0, 0) == 40);
    assert(averageOutput.at(0, 1, 0) == 70);
    assert(averageOutput.at(1, 1, 0) == 20);
}

// -----------------------------------------------------------------------------
// Test 5: invalid slab should throw
// -----------------------------------------------------------------------------
void testInvalidSlabThrows() {
    Volume volume = makeTestVolume();
    MIPProjection projection(0, 5);

    bool exceptionCaught = false;

    try {
        projection.apply(volume);
    }
    catch (const std::out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);
}

// -----------------------------------------------------------------------------
// Test 6: empty volume should throw
// -----------------------------------------------------------------------------
void testEmptyVolumeThrows() {
    Volume volume;
    MinIPProjection projection;

    bool exceptionCaught = false;

    try {
        projection.apply(volume);
    }
    catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);
}

// -----------------------------------------------------------------------------
// Main runner
// -----------------------------------------------------------------------------
int testProjection() {
    std::cout << "Running Projection tests..." << std::endl;

    testMIPWholeVolume();
    std::cout << "  [OK] MIP whole volume" << std::endl;

    testMinIPWholeVolume();
    std::cout << "  [OK] MinIP whole volume" << std::endl;

    testAIPWholeVolume();
    std::cout << "  [OK] AIP whole volume" << std::endl;

    testProjectionSlab();
    std::cout << "  [OK] slab projection" << std::endl;

    testInvalidSlabThrows();
    std::cout << "  [OK] invalid slab exception" << std::endl;

    testEmptyVolumeThrows();
    std::cout << "  [OK] empty volume exception" << std::endl;

    std::cout << "All Projection tests passed." << std::endl;
    return 0;
}
