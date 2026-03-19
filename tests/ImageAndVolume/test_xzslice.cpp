// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

/**
 * Unit tests for XZSlice.
 *
 * Test volume layout  (width=4, height=3, depth=2, channels=1):
 *   Slice z=0:  pixel(x,y) = 10*(x+1) + y
 *   Slice z=1:  pixel(x,y) = 100 + 10*(x+1) + y
 */

 #include "Image/Image.h"
 #include "Volume/Volume.h"
 #include "Slice/slices/XZSlice.h"

 #include <cassert>
 #include <cstdlib>
 #include <iostream>
 #include <stdexcept>
 #include <string>
 #include <vector>

 // -------------------------------------------------------------------------
 // Helper: build test volume directly in memory
 // -------------------------------------------------------------------------

 static const int kW  = 4;
 static const int kH  = 3;
 static const int kD  = 2;
 static const int kCh = 1;

 static Volume buildTestVolume() {
     std::vector<Image> slices;
     for (int z = 0; z < kD; ++z) {
         Image slice(kW, kH, kCh);
         for (int y = 0; y < kH; ++y)
             for (int x = 0; x < kW; ++x)
                 slice.at(x, y, 0) = static_cast<unsigned char>(
                     z * 100 + 10 * (x + 1) + y);
         slices.push_back(slice);
     }
     return Volume(slices);
 }
 
 // -------------------------------------------------------------------------
 // Test cases
 // -------------------------------------------------------------------------
 
 /**
  * XZSlice(y=0) must throw std::invalid_argument because y is 1-indexed.
  */
 static void test_constructor_invalidY_throws() {
     bool caught = false;
     try {
         XZSlice bad(0);
     } catch (const std::invalid_argument&) {
         caught = true;
     }
     assert(caught && "XZSlice(0) must throw std::invalid_argument");
     std::cout << "PASS [1] constructor y=0 throws invalid_argument\n";
 }
 
 /**
  * XZSlice(y > height) must throw std::out_of_range on compute().
  */
 static void test_compute_yOutOfRange_throws(const Volume& vol) {
     XZSlice slicer(kH + 1);  // y = 4, but height = 3
     bool caught = false;
     try {
         slicer.compute(vol);
     } catch (const std::out_of_range&) {
         caught = true;
     }
     assert(caught && "compute() must throw std::out_of_range when y > height");
     std::cout << "PASS [2] compute() y > height throws out_of_range\n";
 }
 
 /**
  * Output image dimensions must be:
  *   width  = volume.width()   (x-axis of volume)
  *   height = volume.depth()   (z-axis of volume)
  *   channels = same as volume
  */
 static void test_outputDimensions(const Volume& vol) {
     XZSlice slicer(1);  // y=1 (first row, valid)
     Image out = slicer.compute(vol);
 
     assert(out.width()    == kW  && "output width  == volume.width()");
     assert(out.height()   == kD  && "output height == volume.depth()");
     assert(out.channels() == kCh && "output channels == volume channels");
 
     std::cout << "PASS [3] output dimensions are (volume.width x volume.depth)\n";
 }
 
 /**
  * name() should return a non-empty string identifying the filter type.
  */
 static void test_name() {
     XZSlice slicer(1);
     assert(!slicer.name().empty() && "name() must not be empty");
     std::cout << "PASS [4] name() returns non-empty string\n";
 }
 
 /**
  * Verify exact pixel values for XZSlice at y=2 (y_idx=1).
  *
  * Row mapping (z-axis is flipped: row 0 = highest z = depth-1):
  *   out.at(col, 0, 0) = slice(1).at(col, 1, 0) = 100 + 10*(col+1) + 1
  *   out.at(col, 1, 0) = slice(0).at(col, 1, 0) =       10*(col+1) + 1
  */
 static void test_pixelValues_y2(const Volume& vol) {
     XZSlice slicer(2);  // 1-indexed y=2 -> y_idx=1
     Image out = slicer.compute(vol);
 
     // Row 0 corresponds to z = depth-1 = 1 (highest z)
     for (int col = 0; col < kW; ++col) {
         const unsigned char expected =
             static_cast<unsigned char>(100 + 10 * (col + 1) + 1);
         assert(out.at(col, 0, 0) == expected &&
                "row 0 must come from highest z-slice");
     }
 
     // Row 1 corresponds to z = 0
     for (int col = 0; col < kW; ++col) {
         const unsigned char expected =
             static_cast<unsigned char>(10 * (col + 1) + 1);
         assert(out.at(col, 1, 0) == expected &&
                "row 1 must come from z=0 slice");
     }
 
     std::cout << "PASS [5] pixel values at y=2 match expected (z-flipped)\n";
 }
 
 /**
  * Verify exact pixel values for XZSlice at y=1 (y_idx=0, first row).
  *   out.at(col, 0, 0) = slice(1).at(col, 0, 0) = 100 + 10*(col+1) + 0
  *   out.at(col, 1, 0) = slice(0).at(col, 0, 0) =       10*(col+1) + 0
  */
 static void test_pixelValues_y1(const Volume& vol) {
     XZSlice slicer(1);  // y_idx=0
     Image out = slicer.compute(vol);
 
     for (int col = 0; col < kW; ++col) {
         const unsigned char row0_expected =
             static_cast<unsigned char>(100 + 10 * (col + 1));
         assert(out.at(col, 0, 0) == row0_expected &&
                "row 0 pixel from z=1 slice at y_idx=0");
 
         const unsigned char row1_expected =
             static_cast<unsigned char>(10 * (col + 1));
         assert(out.at(col, 1, 0) == row1_expected &&
                "row 1 pixel from z=0 slice at y_idx=0");
     }
 
     std::cout << "PASS [6] pixel values at y=1 match expected\n";
 }
 
 /**
  * Different y values must produce different slices (content varies by row).
  */
 static void test_differentY_differentContent(const Volume& vol) {
     Image out1 = XZSlice(1).compute(vol);
     Image out2 = XZSlice(2).compute(vol);
 
     // y=1 and y=2 should differ since the volume rows are not uniform
     bool same = true;
     for (int row = 0; row < kD && same; ++row)
         for (int col = 0; col < kW && same; ++col)
             if (out1.at(col, row, 0) != out2.at(col, row, 0))
                 same = false;
 
     assert(!same && "XZSlice at y=1 and y=2 must produce different images");
     std::cout << "PASS [7] different y values produce different slice content\n";
 }
 
 // -------------------------------------------------------------------------
 // Entry point
 // -------------------------------------------------------------------------
 
 int testXZSlice() {
     try {
         const Volume vol = buildTestVolume();
 
         test_constructor_invalidY_throws();
         test_compute_yOutOfRange_throws(vol);
         test_outputDimensions(vol);
         test_name();
         test_pixelValues_y2(vol);
         test_pixelValues_y1(vol);
         test_differentY_differentContent(vol);
 
     } catch (const std::exception& e) {
         std::cerr << "EXCEPTION: " << e.what() << "\n";
         return EXIT_FAILURE;
     }
 
     std::cout << "All XZSlice tests passed.\n";
     return EXIT_SUCCESS;
 }