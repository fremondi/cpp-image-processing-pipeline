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
#include <cmath> // For std::abs
#include <cstdint>
#include <random>

#include "Image/Image.h"
#include "Filters/colour_correction/SaltPepperNoise.h" 

namespace {

Image applyReferenceSaltPepper(Image image, float amount, std::uint32_t seed) {
    std::mt19937 gen(seed);
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const float randVal = dist(gen);
            if (randVal < amount) {
                const unsigned char noiseValue = (randVal < (amount / 2.0f)) ? 0 : 255;
                const int colourChannels = (image.channels() >= 3) ? 3 : 1;
                for (int c = 0; c < colourChannels; ++c) {
                    image.at(x, y, c) = noiseValue;
                }
            }
        }
    }

    return image;
}

} // namespace

// -----------------------------------------------------------------------------
// Test 1: 0% Noise (No changes should occur)
// -----------------------------------------------------------------------------
void test_zero_percent_noise() {
    std::cout << "Running test_zero_percent_noise...\n";
    
    // Create a 2x2 grayscale image, all pixels set to 128
    std::vector<unsigned char> data(4, 128); 
    Image img(2, 2, 1, data);

    SaltPepperFilter filter(0.0f); // 0%
    filter.apply(img);

    // Every pixel should still be exactly 128
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            assert(img.at(x, y, 0) == 128);
        }
    }
}

// -----------------------------------------------------------------------------
// Test 2: 100% Noise (Every pixel must be pure black or pure white)
// -----------------------------------------------------------------------------
void test_hundred_percent_noise() {
    std::cout << "Running test_hundred_percent_noise...\n";
    
    // Create a 2x2 grayscale image, all pixels set to 128
    std::vector<unsigned char> data(4, 128); 
    Image img(2, 2, 1, data);

    SaltPepperFilter filter(100.0f); // 100%
    filter.apply(img);

    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            unsigned char val = img.at(x, y, 0);
            // The original 128 must be gone; it can ONLY be 0 or 255 now
            assert(val == 0 || val == 255);
        }
    }
}

// -----------------------------------------------------------------------------
// Test 3: Statistical Variance (~50% Noise)
// -----------------------------------------------------------------------------
void test_statistical_variance() {
    std::cout << "Running test_statistical_variance...\n";
    
    // Create a larger 100x100 grayscale image to give the random number 
    // generator enough data points to average out properly. (10,000 pixels)
    int width = 100;
    int height = 100;
    std::vector<unsigned char> data(width * height, 128); 
    Image img(width, height, 1, data);

    SaltPepperFilter filter(50.0f); // Request 50% noise
    filter.apply(img);

    int changed_pixels = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            unsigned char val = img.at(x, y, 0);
            if (val == 0 || val == 255) {
                changed_pixels++;
            } else {
                // If it didn't change, it MUST still be exactly 128
                assert(val == 128);
            }
        }
    }

    // Since it's random, we can't expect exactly 5,000 pixels to change.
    // But it should be reasonably close (e.g., between 4,500 and 5,500).
    assert(changed_pixels > 4500 && changed_pixels < 5500);
}

// -----------------------------------------------------------------------------
// Test 4: RGBA Alpha Preservation
// -----------------------------------------------------------------------------
void test_rgba_alpha_preservation_saltpepper() {
    std::cout << "Running test_rgba_alpha_preservation...\n";
    
    // 1 pixel, 4 channels (RGBA)
    std::vector<unsigned char> data = {128, 128, 128, 50}; // Alpha is 50
    Image img(1, 1, 4, data);

    SaltPepperFilter filter(100.0f); // 100% noise guarantees a hit
    filter.apply(img);

    // RGB channels (0, 1, 2) should be changed to 0 or 255
    assert(img.at(0, 0, 0) == 0 || img.at(0, 0, 0) == 255);
    
    // Because the filter applies the same noise to the whole pixel, 
    // R, G, and B should match each other.
    assert(img.at(0, 0, 0) == img.at(0, 0, 1));
    assert(img.at(0, 0, 0) == img.at(0, 0, 2));

    // Channel 3 (Alpha) MUST remain exactly 50
    assert(img.at(0, 0, 3) == 50);
}

// -----------------------------------------------------------------------------
// Test 5: Seeded benchmark hook matches preserved implementation exactly
// -----------------------------------------------------------------------------
void test_seeded_reference_match() {
    std::cout << "Running test_seeded_reference_match...\n";

    std::vector<unsigned char> data = {
        10,  20,  30, 255,   40,  50,  60, 200,
        70,  80,  90, 150,  100, 110, 120, 100
    };

    Image expected = applyReferenceSaltPepper(Image(2, 2, 4, data), 35.0f, 2026u);
    Image actual(2, 2, 4, data);

    SaltPepperFilter filter(35.0f);
    filter.applyWithSeed(actual, 2026u);

    for (int y = 0; y < actual.height(); ++y) {
        for (int x = 0; x < actual.width(); ++x) {
            for (int c = 0; c < actual.channels(); ++c) {
                assert(actual.at(x, y, c) == expected.at(x, y, c));
            }
        }
    }
}

// -----------------------------------------------------------------------------
// Main Test Runner
// -----------------------------------------------------------------------------
int runSaltPepperTests() {
    try {
        test_zero_percent_noise();
        test_hundred_percent_noise();
        test_statistical_variance();
        test_rgba_alpha_preservation_saltpepper();
        test_seeded_reference_match();
        
        std::cout << "All SaltPepperFilter tests passed successfully!\n";
        return 0; // CTest reads this 0 as a PASS
    } catch (const std::exception& e) {
        std::cerr << "Uncaught exception in tests: " << e.what() << "\n";
        return 1; // CTest reads this 1 as a FAIL
    }
}
