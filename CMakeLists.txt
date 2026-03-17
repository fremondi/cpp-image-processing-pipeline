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

    # core
    src/Image/Image.cpp

    # filters
    src/Filters/sharpening/SharpenFilter.cpp
    src/Filters/emboss/EmbossFilter.cpp

    # utilities
    src/Utils/Kernel.cpp
    src/Utils/Convolution.cpp
    src/Utils/HSV.cpp

    ${HEADER_FILES}
)

target_link_libraries(APImageFilters stdc++)

# Enable testing
include(CTest)
enable_testing()


# Tests

add_executable(test_image_basic
    tests/image/test_image_basic.cpp
    src/Image/Image.cpp
)

target_link_libraries(test_image_basic stdc++)

# Enable testing
include(CTest)
enable_testing()

add_test(NAME ImageTests COMMAND test_image_basic)

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
