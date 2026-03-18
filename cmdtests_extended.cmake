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
