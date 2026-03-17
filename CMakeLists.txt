cmake_minimum_required(VERSION 3.21)

# Project name and version
project(APImageFilters VERSION 1.0)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)

# Define the header files location
file(GLOB_RECURSE HEADER_FILES ${CMAKE_SOURCE_DIR}/src/*.h)

# Add the executable
# Note, you will need to uncomment different files here as you start to add them to your project
add_executable(APImageFilters
    src/main.cpp
    src/Image/Image.cpp
    src/Volume/Volume.cpp
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Filters/colour_correction/ThresholdFilter.cpp
    src/Filters/colour_correction/SaltPepperNoise.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
    src/Filters/colour_correction/BrightnessFilter.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
<<<<<<< HEAD
    src/Filters/edge/EdgeDetectionFilter.cpp
=======
    src/Filters/blur/BoxBlurFilter.cpp
    src/Filters/blur/GaussianBlurFilter.cpp
    src/Filters/blur/MedianBlurFilter.cpp
    src/Utils/Convolution.cpp
    src/Utils/Median.cpp
>>>>>>> a3623d7e537a6c0b7903b7cfb235bfd56c7de04c
    ${HEADER_FILES}
)

add_executable(testimagebasic
    src/Image/Image.cpp
    tests/ImageAndVolume/test_image_basic.cpp
)

add_executable(testthresholdfilter
    src/Image/Image.cpp
    src/Filters/colour_correction/ThresholdFilter.cpp
    tests/Filters/test_filter_threshold.cpp
)

add_executable(testsaltpepper
    tests/Filters/test_saltpepper.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/SaltPepperNoise.cpp
)

add_executable(test_brightness
    tests/Filters/test_brightness.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/BrightnessFilter.cpp
)

add_executable(test_histogram
    tests/Filters/test_histogram.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
)

<<<<<<< HEAD
add_executable(test_edge_filter
    tests/Filters/test_edge.cpp
    src/Image/Image.cpp
    src/Filters/edge/EdgeDetectionFilter.cpp
)

# Enable testing
include(CTest)
enable_testing()


# Tests
=======
add_executable(test_greyscale
    tests/ImageAndVolume/test_greyscale.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
)
>>>>>>> a3623d7e537a6c0b7903b7cfb235bfd56c7de04c

add_executable(test_image_basic
    tests/ImageAndVolume/test_image_basic.cpp
    src/Image/Image.cpp
)

add_executable(test_volume
    tests/ImageAndVolume/test_volume_basic.cpp
    src/Volume/Volume.cpp
    src/Image/Image.cpp
)

add_executable(test_projection
    tests/test_projection.cpp
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Volume/Volume.cpp
    src/Image/Image.cpp
)

add_executable(test_blur_filter
    tests/Filters/test_blur.cpp
    src/Image/Image.cpp
    src/Filters/blur/BoxBlurFilter.cpp
    src/Filters/blur/GaussianBlurFilter.cpp
    src/Filters/blur/MedianBlurFilter.cpp
    src/Utils/Convolution.cpp
    src/Utils/Median.cpp
)

include(CTest)
enable_testing()

add_test(NAME GreyscaleTests COMMAND test_greyscale)
add_test(NAME BrightnessTests COMMAND test_brightness)
add_test(NAME ImageTests COMMAND test_image_basic)
add_test(NAME VolumeTests COMMAND test_volume)
add_test(NAME ProjectionTests COMMAND test_projection)
add_test(NAME LegacyImageTests COMMAND testimagebasic)
add_test(NAME ThresholdFilterTests COMMAND testthresholdfilter)
add_test(NAME SaltPepperTests COMMAND testsaltpepper)
add_test(NAME HistogramTests COMMAND test_histogram)
<<<<<<< HEAD
add_test(NAME EdgeFilterTests COMMAND test_edge_filter)
=======
add_test(NAME BlurFilterTests COMMAND test_blur_filter)
>>>>>>> a3623d7e537a6c0b7903b7cfb235bfd56c7de04c

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
