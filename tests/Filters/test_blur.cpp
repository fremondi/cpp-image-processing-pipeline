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
#include <algorithm>
#include <cmath>

#include "../../src/Image/Image.h"
#include "../../src/Filters/blur/BoxBlurFilter.h"
#include "../../src/Filters/blur/GaussianBlurFilter.h"
#include "../../src/Filters/blur/MedianBlurFilter.h"
#include "../../src/Utils/hist_median.h"

constexpr float TEST_PI = 3.14159265358979323846f;


// generate a simple 3x3 test image with a known pattern for testing
Image createTestImage() {
    std::vector<unsigned char> data = {
        10,  20,  30,
        40,  255, 60,   // Center is an outlier (255)
        70,  80,  90
    };
    // 3 width, 3 height, 1 channel (Greyscale)
    return Image(3, 3, 1, data);
}

Image createGaussianReferenceImage() {
    std::vector<unsigned char> data = {
        10,  20,  30,  40,
        50,  60,  70,  80,
        90,  100, 110, 120,
        130, 140, 150, 160
    };

    return Image(4, 4, 1, data);
}

Image createMedianReferenceImage() {
    std::vector<unsigned char> data = {
        10,  20,  30, 255,   40,  50,  60, 200,   70,  80,  90, 150,
        15, 220,  35, 100,   45,  55,  65,  90,   75,  85,  95,  80,
        20,  30, 240,  70,   50,  60,  70,  60,   80,  90, 100,  50,
        25,  35,  45,  40,   55,  65,  75,  30,   85,  95, 105,  20
    };

    return Image(3, 4, 4, data);
}

Image applyReferenceGaussian(Image image, int kernelSize, float stdev) {
    const int width = image.width();
    const int height = image.height();
    const int radius = kernelSize / 2;
    std::vector<std::vector<float>> kernel(kernelSize, std::vector<float>(kernelSize, 0.0f));

    float sum = 0.0f;
    const float twoSigmaSquared = 2.0f * stdev * stdev;
    const float normalizationPrefix = 1.0f / (TEST_PI * twoSigmaSquared);

    for (int ky = -radius; ky <= radius; ++ky) {
        for (int kx = -radius; kx <= radius; ++kx) {
            const float distanceSquared = static_cast<float>(kx * kx + ky * ky);
            const float weight = normalizationPrefix * std::exp(-distanceSquared / twoSigmaSquared);
            kernel[ky + radius][kx + radius] = weight;
            sum += weight;
        }
    }

    for (auto& row : kernel) {
        for (float& value : row) {
            value /= sum;
        }
    }

    std::vector<unsigned char> out(static_cast<std::size_t>(width) * height, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float weightedSum = 0.0f;

            for (int ky = -radius; ky <= radius; ++ky) {
                for (int kx = -radius; kx <= radius; ++kx) {
                    const int sampleX = std::clamp(x + kx, 0, width - 1);
                    const int sampleY = std::clamp(y + ky, 0, height - 1);
                    weightedSum +=
                        static_cast<float>(image.at(sampleX, sampleY, 0)) *
                        kernel[ky + radius][kx + radius];
                }
            }

            out[static_cast<std::size_t>(y * width + x)] = static_cast<unsigned char>(
                std::clamp(static_cast<int>(std::round(weightedSum)), 0, 255)
            );
        }
    }

    return Image(width, height, 1, out);
}

Image applyReferenceMedian(Image image, int kernelSize) {
    const int width = image.width();
    const int height = image.height();
    const int channels = image.channels();
    const int radius = kernelSize / 2;
    Image result(width, height, channels);

    std::vector<unsigned char> window;
    window.reserve(static_cast<std::size_t>(kernelSize) * kernelSize);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                window.clear();

                for (int ky = -radius; ky <= radius; ++ky) {
                    for (int kx = -radius; kx <= radius; ++kx) {
                        window.push_back(image.getExtended(x + kx, y + ky, c));
                    }
                }

                result.at(x, y, c) = HistogramMedian::findMedian(window);
            }
        }
    }

    return result;
}

void testBoxBlur() {
    std::cout << "Running BoxBlur test... ";
    Image img = createTestImage();
    
    BoxBlurFilter boxFilter(3);
    boxFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 73
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 73 && "BoxBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

void testMedianBlur() {
    std::cout << "Running MedianBlur test... ";
    Image img = createTestImage();
    
    MedianBlurFilter medianFilter(3);
    medianFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 60 (the median of the 9 pixels)
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 60 && "MedianBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

void testGaussianBlur() {
    std::cout << "Running GaussianBlur test... ";
    Image img = createTestImage();
    
    // 3x3 kernel, standard deviation = 1.0f
    GaussianBlurFilter gaussianFilter(3, 1.0f);
    gaussianFilter.apply(img);

    // Expected center pixel (x=1, y=1, c=0) value is 92 (the weighted sum of the 9 pixels)
    unsigned char centerPixel = img.at(1, 1, 0);
    assert(centerPixel == 92 && "GaussianBlur center pixel calculation failed!");
    
    std::cout << "PASS!" << std::endl;
}

void testGaussianBlurMatchesReference() {
    std::cout << "Running GaussianBlur reference test... ";

    Image img = createGaussianReferenceImage();
    Image expected = applyReferenceGaussian(createGaussianReferenceImage(), 5, 1.2f);

    GaussianBlurFilter gaussianFilter(5, 1.2f);
    gaussianFilter.apply(img);

    for (int y = 0; y < img.height(); ++y) {
        for (int x = 0; x < img.width(); ++x) {
            assert(
                img.at(x, y, 0) == expected.at(x, y, 0) &&
                "GaussianBlur optimized path diverged from reference convolution!"
            );
        }
    }

    std::cout << "PASS!" << std::endl;
}

void testMedianBlurMatchesReference() {
    std::cout << "Running MedianBlur reference test... ";

    Image img = createMedianReferenceImage();
    Image expected = applyReferenceMedian(createMedianReferenceImage(), 3);

    MedianBlurFilter medianFilter(3);
    medianFilter.apply(img);

    for (int y = 0; y < img.height(); ++y) {
        for (int x = 0; x < img.width(); ++x) {
            for (int c = 0; c < img.channels(); ++c) {
                assert(
                    img.at(x, y, c) == expected.at(x, y, c) &&
                    "MedianBlur optimized path diverged from reference implementation!"
                );
            }
        }
    }

    std::cout << "PASS!" << std::endl;
}

// This test specifically checks the edge extension logic by verifying the value of a corner pixel after applying a box blur.
void testEdgeExtension() {
    std::cout << "Running Edge Extension test... ";
    Image img = createTestImage();
    
    BoxBlurFilter boxFilter(3);
    boxFilter.apply(img);

    // Test the top-left corner pixel (0, 0)
    // According to the Extend strategy, the surrounding 9 pixels should be:
    // 10, 10, 20
    // 10, 10, 20
    // 40, 40, 255
    // Sum = 415, Average = 415 / 9 = 46.11 -> 46
    unsigned char topLeftPixel = img.at(0, 0, 0);
    assert(topLeftPixel == 46 && "Edge extension logic failed at (0,0)!");
    
    std::cout << "PASS!" << std::endl;
}

int runBlurTests() {
    std::cout << "=== Starting Blur Filter Tests ===" << std::endl;
    
    testBoxBlur();
    testMedianBlur();
    testMedianBlurMatchesReference();
    testGaussianBlur();
    testGaussianBlurMatchesReference();
    testEdgeExtension();
    
    std::cout << "=== All Tests Passed Successfully! ===" << std::endl;
    return 0;
}
