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
    src/Projection/projections/MedianAIPProjection.cpp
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
    src/Filters/volume_filters/VolumeGaussianBlurFilter.cpp
    src/Slice/slices/XZSlice.cpp
    src/Slice/slices/YZSlice.cpp
    src/Utils/Convolution.cpp
    src/Utils/Median.cpp
    src/Utils/hist_median.cpp
    src/Filters/sharpening/SharpenFilter.cpp
    src/Filters/emboss/EmbossFilter.cpp
    src/Utils/Kernel.cpp
    src/Utils/HSV_HSL.cpp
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
    src/Utils/hist_median.cpp
    src/Utils/Kernel.cpp
    src/Utils/HSV_HSL.cpp

    src/Volume/Volume.cpp

    tests/Filters/test_filters_main.cpp
    tests/Filters/test_blur.cpp
    tests/Filters/test_brightness.cpp
    tests/Filters/test_greyscale.cpp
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
    src/Utils/hist_median.cpp
    src/Volume/Volume.cpp
    src/Filters/volume_filters/MedianBlur3D.cpp
    src/Filters/volume_filters/VolumeGaussianBlurFilter.cpp
    src/Slice/slices/XZSlice.cpp
    src/Slice/slices/YZSlice.cpp
    
    src/Projection/Projection.cpp
    src/Projection/projections/MIPProjection.cpp
    src/Projection/projections/MinIPProjection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Projection/projections/MedianAIPProjection.cpp

    tests/ImageAndVolume/test_medianblur3d.cpp
    tests/ImageAndVolume/test_volume_gaussian.cpp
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

add_executable(test_cli_projection
    tests/CommandLine/test_cli_projection.cpp
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
)

add_executable(test_hist_median
    tests/Utils/test_hist_median.cpp
    src/Utils/hist_median.cpp
)

add_executable(filter_speed_compare
    benchmarks/filter_speed_compare.cpp
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    src/Filters/blur/BoxBlurFilter.cpp
    src/Filters/blur/MedianBlurFilter.cpp
    src/Filters/colour_correction/GreyscaleFilter.cpp
    src/Filters/colour_correction/HistogramFilter.cpp
    src/Filters/colour_correction/SaltPepperNoise.cpp
    src/Filters/colour_correction/ThresholdFilter.cpp
    src/Utils/Convolution.cpp
    src/Utils/hist_median.cpp
    src/Utils/HSV_HSL.cpp
)

add_executable(edge_projection_speed_compare
    benchmarks/edge_projection_speed_compare.cpp
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    src/Volume/Volume.cpp
    src/Projection/Projection.cpp
    src/Projection/projections/AIPProjection.cpp
    src/Projection/projections/MedianAIPProjection.cpp
    src/Filters/edge/EdgeDetectionFilter.cpp
    src/Utils/Kernel.cpp
    src/Utils/hist_median.cpp
)

add_executable(emboss_sharpen_speed_compare
    benchmarks/emboss_sharpen_speed_compare.cpp
    src/Image/Image.cpp
    src/Utils/stb_image_impl.cpp
    src/Filters/emboss/EmbossFilter.cpp
    src/Filters/sharpening/SharpenFilter.cpp
    src/Utils/Convolution.cpp
    src/Utils/Kernel.cpp
    src/Utils/HSV_HSL.cpp
)

include(CTest)
enable_testing()

# Keep slower CLI scenarios opt-in so the default developer loop stays fast.
option(
    AP_ENABLE_EXTENDED_CMD_TESTS
    "Enable slower, more computationally expensive command-line tests."
    OFF
)

add_test(
    NAME CommandLineGreyscaleValidation
    COMMAND test_cli_greyscale
            $<TARGET_FILE:APImageFilters>
            ${CMAKE_SOURCE_DIR}/Images/small.png
            ${CMAKE_BINARY_DIR}/output/greyscale_validation.png
)
set_tests_properties(CommandLineGreyscaleValidation PROPERTIES LABELS "cmd;smoke")

add_test(
    NAME CommandLineProjectionValidation
    COMMAND test_cli_projection
            $<TARGET_FILE:APImageFilters>
            ${CMAKE_BINARY_DIR}/output
)
set_tests_properties(CommandLineProjectionValidation PROPERTIES LABELS "cmd;smoke")

add_test(NAME ImageTests COMMAND test_image_basic)
add_test(NAME 2DFilterTests COMMAND test_filters)
add_test(NAME 3DFilterTests COMMAND test_filters_3d)
add_test(NAME HistogramMedianTests COMMAND test_hist_median)

# Keep the default command tests lightweight and always available.
include(${CMAKE_SOURCE_DIR}/cmdtests.cmake)

# The extended suite is intentionally opt-in because it uses larger fixtures
# and heavier filter chains that can noticeably increase CTest runtime.
if(AP_ENABLE_EXTENDED_CMD_TESTS)
    include(${CMAKE_SOURCE_DIR}/cmdtests_extended.cmake)
endif()
