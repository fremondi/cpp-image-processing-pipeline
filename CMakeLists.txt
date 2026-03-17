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
    src/Utils/stb_image_impl.cpp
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
    src/Filters/edge/EdgeDetectionFilter.cpp
    src/Filters/blur/BoxBlurFilter.cpp
    src/Filters/blur/GaussianBlurFilter.cpp
    src/Filters/blur/MedianBlurFilter.cpp
    src/Filters/volume_filters/MedianBlur3D.cpp
    src/Slice/slices/XZSlice.cpp
    src/Slice/slices/YZSlice.cpp
    src/Utils/Convolution.cpp
    src/Utils/Median.cpp
    src/Filters/sharpening/SharpenFilter.cpp
    src/Filters/emboss/EmbossFilter.cpp
    src/Utils/Kernel.cpp
    src/Utils/HSV.cpp
    ${HEADER_FILES}
)

add_executable(test_filters
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    src/Filters/blur/BoxBlurFilter.cpp
    src/Filters/blur/GaussianBlurFilter.cpp
    src/Filters/blur/MedianBlurFilter.cpp
    src/Filters/colour_correction/BrightnessFilter.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
    src/Filters/colour_correction/SaltPepperNoise.cpp
    src/Filters/colour_correction/ThresholdFilter.cpp
    src/Filters/edge/EdgeDetectionFilter.cpp
    src/Filters/emboss/EmbossFilter.cpp
    src/Filters/sharpening/SharpenFilter.cpp
    src/Filters/volume_filters/MedianBlur3D.cpp

    src/Utils/Convolution.cpp
    src/Utils/Median.cpp
    src/Utils/Kernel.cpp
    src/Utils/HSV.cpp

    src/Volume/Volume.cpp

    tests/Filters/test_filters_main.cpp
    tests/Filters/test_blur.cpp
    tests/Filters/test_brightness.cpp
    tests/Filters/test_edge.cpp
    tests/Filters/test_emboss.cpp
    tests/Filters/test_filter_threshold.cpp
    tests/Filters/test_histogram.cpp
    tests/Filters/test_saltpepper.cpp
    tests/Filters/test_sharpen.cpp
)

add_executable(test_filters_3d
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    src/Utils/Median.cpp
    src/Volume/Volume.cpp
    src/Filters/volume_filters/MedianBlur3D.cpp
    src/Slice/slices/XZSlice.cpp
    src/Slice/slices/YZSlice.cpp
    
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp

    tests/ImageAndVolume/test_medianblur3d.cpp
    tests/ImageAndVolume/test_volume_basic.cpp
    tests/ImageAndVolume/test_projection.cpp
    tests/ImageAndVolume/test_3d_main.cpp
    tests/ImageAndVolume/test_xzslice.cpp
    tests/ImageAndVolume/test_yzslice.cpp
)

add_executable(test_image_basic
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    tests/test_image_basic.cpp
)

add_executable(test_cli_greyscale
    tests/CommandLine/test_cli_greyscale.cpp
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
)

include(CTest)
enable_testing()

add_test(NAME GreyscaleTests COMMAND test_greyscale)
add_test(
    NAME CommandLineGreyscaleValidation
    COMMAND test_cli_greyscale
            $<TARGET_FILE:APImageFilters>
            ${CMAKE_SOURCE_DIR}/Images/small.png
            ${CMAKE_BINARY_DIR}/output/greyscale_validation.png
)
add_test(NAME BrightnessTests COMMAND test_brightness)
add_test(NAME ImageTests COMMAND test_image_basic)
add_test(NAME VolumeTests COMMAND test_volume)
add_test(NAME ProjectionTests COMMAND test_projection)
add_test(NAME LegacyImageTests COMMAND testimagebasic)
add_test(NAME ThresholdFilterTests COMMAND testthresholdfilter)
add_test(NAME SaltPepperTests COMMAND testsaltpepper)
add_test(NAME HistogramTests COMMAND test_histogram)
add_test(NAME EdgeFilterTests COMMAND test_edge_filter)
add_test(NAME BlurFilterTests COMMAND test_blur_filter)
add_test(NAME XZSliceTests COMMAND test_xzslice)
add_test(NAME YZSliceTests COMMAND test_yzslice)

# add_test(NAME PrewittTests COMMAND test_prewitt)
# add_test(NAME SobelTests COMMAND test_sobel)
add_test(NAME SharpenTests COMMAND test_sharpen)
add_test(NAME EmbossTests COMMAND test_emboss)

# Provided tests
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)
