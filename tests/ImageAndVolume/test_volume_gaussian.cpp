// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "Image/Image.h"
#include "Volume/Volume.h"
#include "Filters/volume_filters/VolumeGaussianBlurFilter.h"

void test_constructor_rejects_even_kernel() {
    std::cout << "Running test_constructor_rejects_even_kernel...\n";

    bool thrown = false;
    try {
        VolumeGaussianBlurFilter filter(4, 2.0f);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

void test_constructor_rejects_non_positive_sigma() {
    std::cout << "Running test_constructor_rejects_non_positive_sigma...\n";

    bool thrown = false;
    try {
        VolumeGaussianBlurFilter filter(3, 0.0f);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

void test_name() {
    std::cout << "Running test_name...\n";

    VolumeGaussianBlurFilter filter(3, 2.0f);
    assert(filter.name() == "VolumeGaussianBlur");
}

void test_apply_throws_on_empty_volume() {
    std::cout << "Running test_apply_throws_on_empty_volume...\n";

    Volume emptyVolume;
    VolumeGaussianBlurFilter filter(3, 2.0f);

    bool thrown = false;
    try {
        filter.apply(emptyVolume);
    } catch (const std::runtime_error&) {
        thrown = true;
    }

    assert(thrown);
}

void test_constant_volume_remains_constant() {
    std::cout << "Running test_constant_volume_remains_constant...\n";

    std::vector<Image> slices;
    for (int z = 0; z < 3; ++z) {
        std::vector<unsigned char> data(3 * 3, 100);
        slices.emplace_back(3, 3, 1, data);
    }

    Volume volume(slices);
    VolumeGaussianBlurFilter filter(3, 2.0f);
    filter.apply(volume);

    for (int z = 0; z < volume.depth(); ++z) {
        for (int y = 0; y < volume.height(); ++y) {
            for (int x = 0; x < volume.width(); ++x) {
                assert(volume.at(x, y, z, 0) == 100);
            }
        }
    }
}

void test_central_peak_is_smoothed() {
    std::cout << "Running test_central_peak_is_smoothed...\n";

    std::vector<Image> slices;
    for (int z = 0; z < 3; ++z) {
        std::vector<unsigned char> data(3 * 3, 0);
        slices.emplace_back(3, 3, 1, data);
    }

    Volume volume(slices);

    // Put a single bright voxel in the center
    volume.at(1, 1, 1, 0) = 255;

    VolumeGaussianBlurFilter filter(3, 1.0f);
    filter.apply(volume);

    unsigned char center = volume.at(1, 1, 1, 0);
    unsigned char neighbour = volume.at(1, 1, 0, 0);

    // Center should no longer be the original sharp peak
    assert(center < 255);

    // Blur should spread some intensity to neighbours
    assert(neighbour > 0);

    // Center should still be brighter than a neighbouring voxel
    assert(center > neighbour);
}

void testVolumeGaussianBlur() {
    std::cout << "Running VolumeGaussianBlurFilter tests...\n";

    test_constructor_rejects_even_kernel();
    test_constructor_rejects_non_positive_sigma();
    test_name();
    test_apply_throws_on_empty_volume();
    test_constant_volume_remains_constant();
    test_central_peak_is_smoothed();

    std::cout << "VolumeGaussianBlurFilter tests passed successfully!\n";
}