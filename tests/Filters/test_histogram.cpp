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
#include "Filters/colour_correction/HistogramFilter.h"

void test_grayscale_histogram_equalisation() {
    std::cout << "Running test_grayscale_histogram_equalisation...\n";

    // 4 pixels: two dark, two bright
    std::vector<unsigned char> data = {50, 50, 200, 200};
    Image img(4, 1, 1, data);

    HistogramFilter filter;
    filter.apply(img);

    // Equalisation should stretch the histogram so low values go near 0
    // and high values go near 255.
    assert(img.at(0, 0, 0) == 0);
    assert(img.at(1, 0, 0) == 0);
    assert(img.at(2, 0, 0) == 255);
    assert(img.at(3, 0, 0) == 255);
}

void test_rgb_hsv_histogram_equalisation_runs() {
    std::cout << "Running test_rgb_hsv_histogram_equalisation_runs...\n";

    std::vector<unsigned char> data = {
        50,  50,  50,   // darker pixel
        200, 200, 200   // brighter pixel
    };
    Image img(2, 1, 3, data);

    HistogramFilter filter("HSV");
    filter.apply(img);

    // After equalisation, dark should remain dark and bright should remain bright,
    // with values stretched toward extremes.
    assert(img.at(0, 0, 0) == 0);
    assert(img.at(0, 0, 1) == 0);
    assert(img.at(0, 0, 2) == 0);

    assert(img.at(1, 0, 0) == 255);
    assert(img.at(1, 0, 1) == 255);
    assert(img.at(1, 0, 2) == 255);
}

void test_filter_name() {
    std::cout << "Running test_filter_name...\n";

    HistogramFilter filter;
    assert(filter.name() == "Histogram");
}

void test_empty_image_throws() {
    std::cout << "Running test_empty_image_throws...\n";

    Image img;
    HistogramFilter filter;

    bool thrown = false;
    try {
        filter.apply(img);
    } catch (const std::runtime_error&) {
        thrown = true;
    }

    assert(thrown);
}

int runHistogramTests() {
    try {
        test_grayscale_histogram_equalisation();
        test_rgb_hsv_histogram_equalisation_runs();
        test_filter_name();
        test_empty_image_throws();

        std::cout << "All HistogramFilter tests passed successfully!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Uncaught exception in tests: " << e.what() << "\n";
        return 1;
    }
}