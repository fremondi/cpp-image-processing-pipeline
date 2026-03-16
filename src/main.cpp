// A minimal example file showing how to include the stb image headers,
// and how to read and write image files using these headers.
//
// Compilation with (e.g.):
//    g++-15 main.cpp -o main [MacOS]
//    g++ main.cpp -o main [Ubuntu/WSL]
//
// Minimal example written by T.M. Davison (2023-26) [CHANGE THIS!]

// #define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
// #define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>

// Uncomment these as you start to implement the different classes
 #include "Image/Image.h"
// #include "Filter.h"
// #include "Volume.h"
// #include "Projection.h"
// #include "Slice.h"

int main(int argc, char* argv[]) {

    // Load the image from disk.
    // This internally uses stb_image, but the details are hidden inside
    // the Image::loadPNG function.
    // Equivalent to: stbi_load(...)
    Image img = Image::loadPNG("../Images/small.png");

    // Print basic information about the loaded image:
    // width, height and number of channels.
    // Equivalent to printing w, h, c in the original example code.
    std::cout << "Image loaded "
              << img.width() << " x "
              << img.height()
              << " channels: "
              << img.channels()
              << std::endl;

    // Save the image to a new file.
    // This internally calls stb_image_write.
    // Equivalent to: stbi_write_png(...)
    img.savePNG("output.png");

    // No manual memory deallocation is required here.
    // The Image class stores the pixel data inside a std::vector,
    // which automatically frees memory when the object goes out of scope.
    // (Equivalent role to stbi_image_free in the original example.)

    return 0;
}