set(SOURCE_DIR ${CMAKE_SOURCE_DIR})
set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/output)

# Keep the extended suite in a separate include so teams can opt in when they
# want broader CLI coverage without paying the cost on every local edit/test.
function(ap_add_cmd_extended_test test_name timeout_seconds)
    add_test(NAME ${test_name} COMMAND ${ARGN})
    set_tests_properties(
        ${test_name}
        PROPERTIES
            TIMEOUT ${timeout_seconds}
            LABELS "cmd;extended;expensive"
    )
endfunction()


### EXTENDED IMAGE PROCESSING TESTS ###
# These tests intentionally use larger source images and heavier filter chains
# to exercise slower command-line paths under more realistic workloads.
ap_add_cmd_extended_test(LargeGaussianEdgeChain 180 APImageFilters
    -i ${SOURCE_DIR}/Images/vh_anatomy.png
    -b auto
    -r Gaussian 9 2.5
    -e Scharr
    ${OUTPUT_DIR}/large_gaussian_edge_chain.png
)

ap_add_cmd_extended_test(LargeMedianSharpenHistogram 180 APImageFilters
    -i ${SOURCE_DIR}/Images/tienshan.png
    -r Median 7
    -L
    -h HSL
    ${OUTPUT_DIR}/large_median_sharpen_histogram.png
)

ap_add_cmd_extended_test(LargeEmbossThresholdChain 180 APImageFilters
    -i ${SOURCE_DIR}/Images/vh_anatomy_sp15.png
    -m 3.0 NE HSL
    -t 96 HSL
    ${OUTPUT_DIR}/large_emboss_threshold_chain.png
)

# Mix long and short flags in a deeper pipeline so we exercise both parsing
# styles while also stacking multiple expensive 2D filters on a larger image.
ap_add_cmd_extended_test(DeepMixedFlagImagePipeline 240 APImageFilters
    -i ${SOURCE_DIR}/Images/vh_anatomy_sp15.png
    --brightness auto
    -h HSV
    -r Gaussian 7 1.8
    --blur Median 3
    -L
    --edge Sobel
    ${OUTPUT_DIR}/deep_mixed_flag_image_pipeline.png
)

# Unknown options are deliberately ignored by the CLI, so this test makes sure
# a noisy argument list still completes and applies the valid filters that
# follow it.
ap_add_cmd_extended_test(AdversarialUnknownOptionRecovery 180 APImageFilters
    -i ${SOURCE_DIR}/Images/vh_anatomy.png
    --unknown-switch
    stray-token
    -g
    -r Box 9
    -e RobertsCross
    ${OUTPUT_DIR}/adversarial_unknown_option_recovery.png
)


### EXTENDED VOLUME PROCESSING TESTS ###
# The bundled volume is still modest in size, so the extra cost here comes from
# larger kernels and full-range processing rather than larger input dimensions.
ap_add_cmd_extended_test(FullVolumeGaussianMedianAIP 240 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol
    -r Gaussian 5 1.5
    -p medianAIP
    ${OUTPUT_DIR}/full_volume_gaussian_median_aip.png
)

ap_add_cmd_extended_test(FullVolumeMedianMIP 240 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol
    -r Median 5
    -p MIP
    ${OUTPUT_DIR}/full_volume_median_mip.png
)

ap_add_cmd_extended_test(FullVolumeGaussianXZSlice 240 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol
    -r Gaussian 5 2.0
    -s XZ 16
    ${OUTPUT_DIR}/full_volume_gaussian_xz_slice.png
)

# This path stresses projection-window parsing and then forces the CLI to run
# 2D image filters on the generated projection before saving the result.
ap_add_cmd_extended_test(ProjectionWindowWithPostFilters 240 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol
    -r Median 5
    -p meanAIP 4 28
    -g
    -e Sobel
    ${OUTPUT_DIR}/projection_window_with_post_filters.png
)

# Keep one volume test slightly adversarial as well by mixing extension parsing,
# partial-volume loading, and post-slice filtering in a single command.
ap_add_cmd_extended_test(SliceWindowExtensionPostFilters 240 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol
    -x .png
    -f 2
    -l 29
    -s YZ 16
    -g
    -L
    ${OUTPUT_DIR}/slice_window_extension_post_filters.png
)
