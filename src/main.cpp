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
// #include "Filters/Filter.h"
// #include "Volume.h"
// #include "Projection.h"
// #include "Slice.h"

#include "Filters/colour_correction/GreyscaleFilter.h"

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

    // Greyscale conversion example:
    Image gracehopperImg = Image::loadPNG("../Images/gracehopper.png");

    /*
        Create a GreyscaleFilter object.

        Filters operate directly on the Image object and modify it
        in-place via the apply(Image&) method.
    */
    GreyscaleFilter greyscale;
    /*
        Apply the greyscale conversion to the image.

        Each pixel's RGB values are converted to a single luminance value
        using the formula:

            grey = 0.2126R + 0.7152G + 0.0722B

        The resulting value replaces the R, G and B channels so that
        the output image remains a 3-channel image.
    */
    greyscale.apply(gracehopperImg);
    /*
        Save the processed image.

        The output file will be written to the build/ folder
        when running through CMake, which is already gitignored.
    */
    gracehopperImg.savePNG("gracehopper_greyscale.png");

    std::cout << "Saved greyscale image\n";

    return 0;
}