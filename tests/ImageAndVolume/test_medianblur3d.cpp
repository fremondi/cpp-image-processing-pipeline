// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>

#include "Image/Image.h"
#include "Volume/Volume.h"
#include "Filters/volume_filters/MedianBlur3D.h"

// Helper function to quickly mock up a 3D volume in memory
Volume createTestVolume(int width, int height, int depth, unsigned char fill_value) {
    std::vector<Image> slices;
    for (int z = 0; z < depth; ++z) {
        // 1 channel (grayscale) filled with our test value
        std::vector<unsigned char> data(width * height * 1, fill_value); 
        slices.emplace_back(width, height, 1, data);
    }
    return Volume(std::move(slices));
}

// -----------------------------------------------------------------------------
// Test 1: A completely uniform volume should remain unchanged
// -----------------------------------------------------------------------------
void test_uniform_volume() {
    Volume vol = createTestVolume(4, 4, 4, 100);
    
    MedianBlur3D filter(3);
    filter.apply(vol);

    for (int z = 0; z < vol.depth(); ++z) {
        for (int y = 0; y < vol.height(); ++y) {
            for (int x = 0; x < vol.width(); ++x) {
                assert(vol.at(x, y, z, 0) == 100);
            }
        }
    }
}

// -----------------------------------------------------------------------------
// Test 2: A single noise spike should be completely erased
// -----------------------------------------------------------------------------
void test_impulse_noise_removal() {
    // 3x3x3 volume of pure black (0)
    Volume vol = createTestVolume(3, 3, 3, 0);
    
    // Add a single bright "salt" noise voxel right in the dead center
    vol.at(1, 1, 1, 0) = 255;

    MedianBlur3D filter(3);
    filter.apply(vol);

    // The 3x3x3 neighborhood around the center contains 26 zeros and 1 '255'.
    // The median of that list is 0. The spike should vanish.
    assert(vol.at(1, 1, 1, 0) == 0);
}

// -----------------------------------------------------------------------------
// Test 3: Calculate a perfectly predictable median
// -----------------------------------------------------------------------------
void test_known_median() {
    // 3x3x3 volume
    Volume vol = createTestVolume(3, 3, 3, 0);

    // There are 27 voxels in a 3x3x3 volume.
    // Let's set 13 voxels to 10, 1 voxel to 50, and 13 voxels to 100.
    // If we sort that list, the exact middle value (the 14th item) will be 50.
    int count = 0;
    for (int z = 0; z < 3; ++z) {
        for (int y = 0; y < 3; ++y) {
            for (int x = 0; x < 3; ++x) {
                if (count < 13) {
                    vol.at(x, y, z, 0) = 10;
                } else if (count == 13) {
                    vol.at(x, y, z, 0) = 50; // The predictable median
                } else {
                    vol.at(x, y, z, 0) = 100;
                }
                count++;
            }
        }
    }

    MedianBlur3D filter(3);
    filter.apply(vol);

    // The center voxel (1, 1, 1) looks at all 27 voxels around it.
    // Its new value should be exactly 50.
    assert(vol.at(1, 1, 1, 0) == 50);
}

// -----------------------------------------------------------------------------
// Test 4: Exception handling for bad inputs
// -----------------------------------------------------------------------------
void test_invalid_kernel_size() {
    bool caught_even = false;
    bool caught_negative = false;

    try {
        MedianBlur3D filter(4); // Even numbers not allowed
    } catch (const std::invalid_argument&) {
        caught_even = true;
    }

    try {
        MedianBlur3D filter(-3); // Negative numbers not allowed
    } catch (const std::invalid_argument&) {
        caught_negative = true;
    }

    assert(caught_even);
    assert(caught_negative);
}

int testMedianBlur3D() {
    try {
        std::cout << "Running MedianBlur3D tests...\n";

        test_uniform_volume();
        std::cout << "  [OK] Uniform volume test\n";
        
        test_impulse_noise_removal();
        std::cout << "  [OK] Impulse noise removal test\n";
        
        test_known_median();
        std::cout << "  [OK] Known median calculation test\n";
        
        test_invalid_kernel_size();
        std::cout << "  [OK] Invalid kernel size exception test\n";

        std::cout << "All MedianBlur3D tests passed successfully!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Uncaught exception in tests: " << e.what() << "\n";
        return 1;
    }
}