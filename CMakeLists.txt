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
<<<<<<< HEAD
    src/Volume/Volume.cpp
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Filters/colour/ThresholdFilter.cpp
    src/Filters/colour/SaltPepperNoise.cpp
    ${HEADER_FILES}
)

add_executable(testimagebasic
    src/Image/Image.cpp
    tests/ImageAndVolume/test_image_basic.cpp
=======
    src/Filters/colour_correction/ThresholdFilter.cpp
    src/Filters/colour_correction/SaltPepperNoise.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
>>>>>>> origin/main
    ${HEADER_FILES}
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

add_executable(test_histogram
    tests/Filters/test_histogram.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
)

add_executable(test_image_basic
    tests/ImageAndVolume/test_image_basic.cpp
    src/Image/Image.cpp
)

add_executable(test_volume
    tests/ImageAndVolume/test_volume_basic.cpp
    src/Volume/Volume.cpp
    src/Image/Image.cpp
)

<<<<<<< HEAD
add_executable(test_projection
    tests/test_projection.cpp
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Volume/Volume.cpp
    src/Image/Image.cpp
)

include(CTest)
enable_testing()

add_test(NAME ImageTests COMMAND test_image_basic)
add_test(NAME VolumeTests COMMAND test_volume)
add_test(NAME ProjectionTests COMMAND test_projection)
add_test(NAME LegacyImageTests COMMAND testimagebasic)
add_test(NAME ThresholdFilterTests COMMAND testthresholdfilter)
add_test(NAME SaltPepperTests COMMAND testsaltpepper)
=======
add_executable(test_greyscale
    tests/ImageAndVolume/test_greyscale.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
)

add_test(NAME GreyscaleTests COMMAND test_greyscale)

add_test(NAME ImageTests COMMAND test_image_basic)
add_test(NAME ThresholdFilterTests COMMAND testthresholdfilter)
add_test(NAME SaltPepperTests COMMAND testsaltpepper)
add_test(NAME VolumeTests COMMAND test_volume)
add_test(NAME HistogramTests COMMAND test_histogram)
>>>>>>> origin/main

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
