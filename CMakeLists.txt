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
=======
    src/Filters/colour/ThresholdFilter.cpp
    src/Filters/colour/SaltPepperNoise.cpp
    ${HEADER_FILES}
)

add_executable(testimagebasic
    src/Image/Image.cpp
    tests/ImageAndVolume/test_image_basic.cpp
    ${HEADER_FILES}
)

add_executable(testthresholdfilter
    src/Image/Image.cpp
    src/Filters/colour/ThresholdFilter.cpp
<<<<<<< HEAD
    tests/image/test_filter_threshold.cpp
>>>>>>> origin/main
=======
    tests/ImageAndVolume/test_filter_threshold.cpp
>>>>>>> origin/main
    ${HEADER_FILES}
)

# Enable testing
include(CTest)
enable_testing()


# Tests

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

# Enable testing
include(CTest)
enable_testing()

add_test(NAME ImageTests COMMAND test_image_basic)
<<<<<<< HEAD
add_test(NAME VolumeTests COMMAND test_volume)
add_test(NAME ProjectionTests COMMAND test_projection)
=======
add_test(NAME LegacyImageTests COMMAND testimagebasic)
add_test(NAME ThresholdFilterTests COMMAND testthresholdfilter)
>>>>>>> origin/main

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
