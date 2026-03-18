set(SOURCE_DIR ${CMAKE_SOURCE_DIR})
set(BINARY_DIR ${CMAKE_BINARY_DIR})
set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/output)

# Ensure the output directory exists when running cmake
file(MAKE_DIRECTORY ${OUTPUT_DIR})

# Centralise the shared command-test properties so the default suite stays
# easy to extend without repeating the same timeout/label boilerplate.
function(ap_add_cmd_smoke_test test_name timeout_seconds)
    add_test(NAME ${test_name} COMMAND ${ARGN})
    set_tests_properties(
        ${test_name}
        PROPERTIES
            TIMEOUT ${timeout_seconds}
            LABELS "cmd;smoke"
    )
endfunction()


### TEST IMAGE PROCESSING FUNCTIONALITY ###
ap_add_cmd_smoke_test(Brightness1 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -b 100 ${OUTPUT_DIR}/brightness1.png)
ap_add_cmd_smoke_test(Brightness2 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --brightness -100 ${OUTPUT_DIR}/brightness2.png)
ap_add_cmd_smoke_test(Greyscale1 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -g ${OUTPUT_DIR}/greyscale1.png)
ap_add_cmd_smoke_test(Greyscale2 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --greyscale ${OUTPUT_DIR}/greyscale2.png)
ap_add_cmd_smoke_test(HistogramHSV 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -h HSV ${OUTPUT_DIR}/histogram1.png)
ap_add_cmd_smoke_test(HistogramHSL 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --histogram HSL ${OUTPUT_DIR}/histogram2.png)
ap_add_cmd_smoke_test(BlurGaussian 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -r Gaussian 5 2.0 ${OUTPUT_DIR}/blur1.png)
ap_add_cmd_smoke_test(BlurBox 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -r Box 7 ${OUTPUT_DIR}/blur2.png)
ap_add_cmd_smoke_test(BlurMedian 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --blur Median 3 ${OUTPUT_DIR}/blur3.png)
ap_add_cmd_smoke_test(EdgeSobel 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --edge Sobel ${OUTPUT_DIR}/edge1.png)
ap_add_cmd_smoke_test(EdgePrewitt 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --edge Prewitt ${OUTPUT_DIR}/edge2.png)
ap_add_cmd_smoke_test(EdgeScharr 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -e Scharr ${OUTPUT_DIR}/edge3.png)
ap_add_cmd_smoke_test(EdgeRobertsCross 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -e RobertsCross ${OUTPUT_DIR}/edge4.png)
ap_add_cmd_smoke_test(Sharpen1 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -L ${OUTPUT_DIR}/sharpen1.png)
ap_add_cmd_smoke_test(Sharpen2 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --sharpen ${OUTPUT_DIR}/sharpen2.png)
ap_add_cmd_smoke_test(SaltPepper5 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --saltpepper 5 ${OUTPUT_DIR}/saltpepper1.png)
ap_add_cmd_smoke_test(SaltPepper75 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -n 75 ${OUTPUT_DIR}/saltpepper2.png)
ap_add_cmd_smoke_test(ThresholdHSV128 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --threshold 128 HSV ${OUTPUT_DIR}/threshold1.png)
ap_add_cmd_smoke_test(ThresholdHSL64 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -t 64 HSL ${OUTPUT_DIR}/threshold2.png)
ap_add_cmd_smoke_test(EmbossNW 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png --emboss 2.5 NW HSV ${OUTPUT_DIR}/embossNW.png)
ap_add_cmd_smoke_test(EmbossSE 10 APImageFilters -i ${SOURCE_DIR}/Images/small.png -m 3.5 NW HSV ${OUTPUT_DIR}/embossSE.png)
ap_add_cmd_smoke_test(MultiFilter 60 APImageFilters
    -i ${SOURCE_DIR}/Images/small.png -b 100 -g -r Gaussian 5 1.0 -e Sobel ${OUTPUT_DIR}/multifilter.png
)

### TEST CORE VOLUME PROCESSING FUNCTIONALITY ###
ap_add_cmd_smoke_test(SliceXZ 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol -s XZ 16 ${OUTPUT_DIR}/sliceXZ.png)
ap_add_cmd_smoke_test(SliceYZ 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol --slice YZ 16 ${OUTPUT_DIR}/sliceYZ.png)
ap_add_cmd_smoke_test(ProjectionMIP 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol -p MIP ${OUTPUT_DIR}/projectionMIP.png)
ap_add_cmd_smoke_test(ProjectionMinIP 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol --projection MinIP ${OUTPUT_DIR}/projectionMinIP.png)
ap_add_cmd_smoke_test(ProjectionMeanAIP 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol -p meanAIP ${OUTPUT_DIR}/projectionMeanAIP.png)
ap_add_cmd_smoke_test(ProjectionMedianAIP 60 APImageFilters -d ${SOURCE_DIR}/Scans/TestVolume/vol -p medianAIP ${OUTPUT_DIR}/projectionMedianAIP.png)

# Also test with filtering
ap_add_cmd_smoke_test(SliceXZGaussian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol -r Gaussian 3 2.0 -s XZ 16 ${OUTPUT_DIR}/sliceXZGaussian.png
)
ap_add_cmd_smoke_test(SliceYZMedian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol --blur Median 3 --slice YZ 16 ${OUTPUT_DIR}/sliceYZMedian.png
)
ap_add_cmd_smoke_test(ProjectionMIPGaussian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol -r Gaussian 3 1.0 -p MIP ${OUTPUT_DIR}/projectionMIPGaussian.png
)
ap_add_cmd_smoke_test(ProjectionMinIPMedian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol --blur Median 3 --projection MIP ${OUTPUT_DIR}/projectionMIPMedian.png
)

# And test the thin slab functionality
ap_add_cmd_smoke_test(ThinSlabSliceXZ 60 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol -f 4 -l 28 -s XZ 16 ${OUTPUT_DIR}/sliceXZthinslab.png
)
ap_add_cmd_smoke_test(ThinSlabSliceYZ 60 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol --first 4 --last 28 -s YZ 16 ${OUTPUT_DIR}/sliceYZthinslab.png
)
ap_add_cmd_smoke_test(ThinSlabProjectionMIP 60 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol -f 4 -l 28 -p MIP ${OUTPUT_DIR}/projectionMIPthinslab.png
)
ap_add_cmd_smoke_test(ThinSlabProjectionMinIP 60 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol --first 4 --last 28 --projection MinIP ${OUTPUT_DIR}/projectionMinIPthinslab.png
)
ap_add_cmd_smoke_test(ThinSlabSliceXZGaussian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol -f 4 -l 28 -r Gaussian 3 2.0 -s XZ 16 ${OUTPUT_DIR}/sliceXZGaussianthinslab.png
)
ap_add_cmd_smoke_test(ThinSlabProjectMIPMedian 120 APImageFilters
    -d ${SOURCE_DIR}/Scans/TestVolume/vol --first 4 --last 28 -r Median 3 -p MIP ${OUTPUT_DIR}/projectionMIPMedianthinslab.png
)
