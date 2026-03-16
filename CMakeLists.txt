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
    # src/Filters/Filter.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
    src/Image/Image.cpp
    #src/Projection.cpp
    #src/Slice.cpp
    #src/Volume.cpp
    ${HEADER_FILES}
)

# Tests

add_executable(test_image_basic
    tests/image/test_image_basic.cpp
    src/Image/Image.cpp
)

add_executable(test_greyscale
    tests/image/test_greyscale.cpp
    src/Image/Image.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
)

add_test(NAME GreyscaleTests COMMAND test_greyscale)

# Enable testing
include(CTest)
enable_testing()

add_test(NAME ImageTests COMMAND test_image_basic)

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
