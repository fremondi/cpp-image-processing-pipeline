// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Projection/projections/AIPProjection.h"
#include "Projection/projections/MedianAIPProjection.h"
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

Volume makeMedianContrastVolume() {
    Image img1(2, 2, 1);
    Image img2(2, 2, 1);
    Image img3(2, 2, 1);
    Image img4(2, 2, 1);

    img1.at(0, 0, 0) = 0;
    img1.at(1, 0, 0) = 10;
    img1.at(0, 1, 0) = 255;
    img1.at(1, 1, 0) = 0;

    img2.at(0, 0, 0) = 0;
    img2.at(1, 0, 0) = 20;
    img2.at(0, 1, 0) = 0;
    img2.at(1, 1, 0) = 255;

    img3.at(0, 0, 0) = 20;
    img3.at(1, 0, 0) = 30;
    img3.at(0, 1, 0) = 0;
    img3.at(1, 1, 0) = 255;

    img4.at(0, 0, 0) = 255;
    img4.at(1, 0, 0) = 40;
    img4.at(0, 1, 0) = 0;
    img4.at(1, 1, 0) = 255;

    return Volume({img1, img2, img3, img4});
}

Volume makeMedianRgbVolume() {
    Image img1(1, 1, 3);
    Image img2(1, 1, 3);
    Image img3(1, 1, 3);

    img1.at(0, 0, 0) = 10;
    img1.at(0, 0, 1) = 200;
    img1.at(0, 0, 2) = 40;

    img2.at(0, 0, 0) = 40;
    img2.at(0, 0, 1) = 20;
    img2.at(0, 0, 2) = 90;

    img3.at(0, 0, 0) = 30;
    img3.at(0, 0, 1) = 120;
    img3.at(0, 0, 2) = 10;

    return Volume({img1, img2, img3});
}

Volume makeAverageRgbVolume() {
    Image img1(1, 1, 3);
    Image img2(1, 1, 3);
    Image img3(1, 1, 3);

    img1.at(0, 0, 0) = 9;
    img1.at(0, 0, 1) = 60;
    img1.at(0, 0, 2) = 150;

    img2.at(0, 0, 0) = 12;
    img2.at(0, 0, 1) = 30;
    img2.at(0, 0, 2) = 120;

    img3.at(0, 0, 0) = 15;
    img3.at(0, 0, 1) = 90;
    img3.at(0, 0, 2) = 90;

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
// Test 4: average intensity projection preserves RGB channel ordering
// -----------------------------------------------------------------------------
void testAIPRgbVolume() {
    Volume volume = makeAverageRgbVolume();
    AIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.width() == 1);
    assert(output.height() == 1);
    assert(output.channels() == 3);

    assert(output.at(0, 0, 0) == 12);
    assert(output.at(0, 0, 1) == 60);
    assert(output.at(0, 0, 2) == 120);
}

// -----------------------------------------------------------------------------
// Test 5: projection over a slab only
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
// Test 6: median intensity projection over the whole volume
// -----------------------------------------------------------------------------
void testMedianAIPWholeVolume() {
    Volume volume = makeMedianContrastVolume();
    MedianAIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.width() == 2);
    assert(output.height() == 2);
    assert(output.channels() == 1);

    assert(output.at(0, 0, 0) == 10);
    assert(output.at(1, 0, 0) == 25);
    assert(output.at(0, 1, 0) == 0);
    assert(output.at(1, 1, 0) == 255);
}

// -----------------------------------------------------------------------------
// Test 7: median projection over a slab only
// -----------------------------------------------------------------------------
void testMedianAIPSlab() {
    Volume volume = makeMedianContrastVolume();
    MedianAIPProjection medianProjection(1, 3);

    Image medianOutput = medianProjection.apply(volume);

    assert(medianOutput.at(0, 0, 0) == 20);
    assert(medianOutput.at(1, 0, 0) == 30);
    assert(medianOutput.at(0, 1, 0) == 0);
    assert(medianOutput.at(1, 1, 0) == 255);

    AIPProjection meanProjection(1, 3);
    Image meanOutput = meanProjection.apply(volume);

    assert(meanOutput.at(0, 0, 0) == 91);
    assert(meanOutput.at(0, 0, 0) != medianOutput.at(0, 0, 0));
}

// -----------------------------------------------------------------------------
// Test 8: median projection preserves per-channel ordering for RGB data
// -----------------------------------------------------------------------------
void testMedianAIPRgbVolume() {
    Volume volume = makeMedianRgbVolume();
    MedianAIPProjection projection;

    Image output = projection.apply(volume);

    assert(output.width() == 1);
    assert(output.height() == 1);
    assert(output.channels() == 3);

    assert(output.at(0, 0, 0) == 30);
    assert(output.at(0, 0, 1) == 120);
    assert(output.at(0, 0, 2) == 40);
}

// -----------------------------------------------------------------------------
// Test 9: invalid slab should throw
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
// Test 10: empty volume should throw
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

    testAIPRgbVolume();
    std::cout << "  [OK] AIP RGB volume" << std::endl;

    testProjectionSlab();
    std::cout << "  [OK] slab projection" << std::endl;

    testMedianAIPWholeVolume();
    std::cout << "  [OK] median AIP whole volume" << std::endl;

    testMedianAIPSlab();
    std::cout << "  [OK] median AIP slab" << std::endl;

    testMedianAIPRgbVolume();
    std::cout << "  [OK] median AIP RGB volume" << std::endl;

    testInvalidSlabThrows();
    std::cout << "  [OK] invalid slab exception" << std::endl;

    testEmptyVolumeThrows();
    std::cout << "  [OK] empty volume exception" << std::endl;

    std::cout << "All Projection tests passed." << std::endl;
    return 0;
}
