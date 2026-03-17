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
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <stdexcept>

#include "Image/Image.h"
#include "Filters/Filter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Filters/colour_correction/SaltPepperNoise.h"
#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Filters/colour_correction/HistogramFilter.h"
<<<<<<< HEAD
#include "Filters/edge/EdgeDetectionFilter.h"
=======
#include "Filters/colour_correction/BrightnessFilter.h"

namespace {

/*
    Parse a complete integer token for command-line options that may accept
    signed values such as brightness offsets.
*/
std::optional<int> parseIntegerArgument(const std::string& token)
{
    try {
        std::size_t parsedLength = 0;
        int value = std::stoi(token, &parsedLength);
        if (parsedLength == token.size()) {
            return value;
        }
    } catch (const std::exception&) {
        return std::nullopt;
    }

    return std::nullopt;
}

/*
    Keep the example workflow in a helper so the main command-line execution
    path can return immediately after processing a user request.
*/
void runFilterExamples()
{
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

    // Brightness adjustment example:
    Image brightenedGracehopper = Image::loadPNG("../Images/gracehopper.png");

    /*
        Create a BrightnessFilter in manual mode.

        A positive offset brightens the image, while a negative offset would
        darken it. The filter clamps results so every channel stays within
        the valid 0 to 255 range.
    */
    BrightnessFilter brighten(25);
    brighten.apply(brightenedGracehopper);
    brightenedGracehopper.savePNG("gracehopper_brightness.png");

    std::cout << "Saved brightness-adjusted image\n";
}

} // namespace
>>>>>>> origin/main

int main(int argc, char* argv[]) {
    /*
        Run the hard-coded examples only when explicitly requested so that
        normal CLI usage and automated tests are not affected by example I/O.
    */
    if (argc == 2 && std::string(argv[1]) == "--run-examples") {
        try {
            runFilterExamples();
            return 0;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

    // Argument Validation
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <-i image | -d volume> [filters...] <output_image>\n";
        std::cerr << "Example mode: " << argv[0] << " --run-examples\n";
        return 1;
    }

    try {
        std::string input_flag = argv[1];
        std::string input_path = argv[2];
        std::string output_path = argv[argc - 1];

        bool is_volume = false;
        if (input_flag == "-d") {
            is_volume = true;
        } else if (input_flag != "-i") {
            throw std::invalid_argument("First option must be '-i <input_image>' or '-d <data_volume>'.");
        }

        std::vector<std::unique_ptr<Filter>> filters;

        for (int i = 3; i < argc - 1; ++i) {
            std::string arg = argv[i];

            // ---------------------------------------------------------
            // IMAGE PROCESSING FILTERS
            // ---------------------------------------------------------

            // --- THRESHOLD FILTER ---
            if (arg == "--threshold" || arg == "-t") {
                if (i + 1 >= argc - 1) {
                    throw std::invalid_argument("Threshold filter requires a <value>.");
                }
                
                int value = std::stoi(argv[++i]); 
                std::string type = "HSV"; 

                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    if (next_arg == "HSL" || next_arg == "HSV") {
                        type = next_arg; 
                        i++; 
                    }
                }
                filters.push_back(std::make_unique<ThresholdFilter>(value, type));
            }

            // --- SALT AND PEPPER NOISE ---
            else if (arg == "--saltpepper" || arg == "-n") {
                if (i + 1 >= argc - 1) {
                    throw std::invalid_argument("Salt and pepper filter requires an <amount> percentage.");
                }
                
                float amount = std::stof(argv[++i]); 
                
                if (amount < 0.0f || amount > 100.0f) {
                    throw std::invalid_argument("Salt and pepper amount must be between 0 and 100.");
                }
                filters.push_back(std::make_unique<SaltPepperFilter>(amount));
            }

            // --- GREYSCALE FILTER ---
            else if (arg == "--greyscale" || arg == "-g") {
                std::cout << "Warning: Greyscale filter parsed but not yet implemented.\n";
                // No arguments to consume
            }

            // --- BRIGHTNESS FILTER ---
            else if (arg == "--brightness" || arg == "-b") {
                /*
                    Brightness accepts either:
                    - an integer offset in the range -255 to 255
                    - the keyword "auto"
                    - no extra argument, which defaults to automatic mode
                */
                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];

                    if (next_arg == "auto") {
                        i++;
                        filters.push_back(std::make_unique<BrightnessFilter>());
                    } else if (const std::optional<int> value = parseIntegerArgument(next_arg)) {
                        i++;
                        filters.push_back(std::make_unique<BrightnessFilter>(*value));
                    } else {
                        filters.push_back(std::make_unique<BrightnessFilter>());
                    }
                } else {
                    filters.push_back(std::make_unique<BrightnessFilter>());
                }
            }

            // --- HISTOGRAM EQUALISATION ---
            else if (arg == "--histogram" || arg == "-h") {
                std::string type = "HSV";

                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    if (next_arg == "HSV" || next_arg == "HSL") {
                        type = next_arg;
                        i++;
                    }
                }

                filters.push_back(std::make_unique<HistogramFilter>(type));
            }

            // --- BLUR FILTER ---
            else if (arg == "--blur" || arg == "-r") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Blur requires <type> and <size>.");
                std::string type = argv[++i]; // Consume <type>
                i++;                          // Consume <size>
                
                // If type is Gaussian, there might be a 3rd argument for <stdev>
                // We check if the next argument doesn't start with '-' to guess if it's a number
                if (type == "Gaussian" && i + 1 < argc - 1 && argv[i + 1][0] != '-') {
                    i++; // Consume <stdev>
                }
                std::cout << "Warning: Blur filter parsed but not yet implemented.\n";
            }

            // --- EDGE DETECTION ---
            else if (arg == "--edge" || arg == "-e") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Edge requires a <type>.");
                std::string type = argv[++i];
                filters.push_back(std::make_unique<EdgeDetectionFilter>(type));
            }

            // --- LAPLACIAN SHARPENING ---
            else if (arg == "--sharpen" || arg == "-L") {
                std::cout << "Warning: Sharpen filter parsed but not yet implemented.\n";
                // No arguments to consume
            }

            // --- EMBOSS FILTER ---
            else if (arg == "--emboss" || arg == "-m") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Emboss requires <strength> and <direction>.");
                i += 2; // Consume <strength> and <direction>
                
                // Peek for optional <type>
                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    if (next_arg == "HSV" || next_arg == "HSL") {
                        i++; // Consume <type>
                    }
                }
                std::cout << "Warning: Emboss filter parsed but not yet implemented.\n";
            }

            // ---------------------------------------------------------
            // VOLUME PROCESSING OPTIONS
            // ---------------------------------------------------------
            
            else if (arg == "--first" || arg == "-f") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --first requires an <index>.");
                i++; // Consume <index>
                std::cout << "Warning: Volume --first parsed but not yet implemented.\n";
            }
            else if (arg == "--last" || arg == "-l") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --last requires an <index>.");
                i++; // Consume <index>
                std::cout << "Warning: Volume --last parsed but not yet implemented.\n";
            }
            else if (arg == "--extension" || arg == "-x") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --extension requires an <ext>.");
                i++; // Consume <ext>
                std::cout << "Warning: Volume --extension parsed but not yet implemented.\n";
            }
            else if (arg == "--slice" || arg == "-s") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Volume --slice requires <plane> and <constant>.");
                i += 2; // Consume <plane> and <constant>
                std::cout << "Warning: Volume --slice parsed but not yet implemented.\n";
            }
            else if (arg == "--projection" || arg == "-p") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --projection requires a <type>.");
                i++; // Consume <type>
                std::cout << "Warning: Volume --projection parsed but not yet implemented.\n";
            }
            
            // ---------------------------------------------------------
            // UNKNOWN OPTION CATCH-ALL
            // ---------------------------------------------------------
            else {
                throw std::invalid_argument("Unknown command line option: " + arg);
            }
        }

        // Execute command
        if (!is_volume) {
            std::cout << "Loading image: " << input_path << "\n";
            Image img = Image::loadPNG(input_path);

            // Loop through filters and apply
            for (const auto& filter : filters) {
                std::cout << "Applying " << filter->name() << "...\n";
                filter->apply(img);
            }

            std::cout << "Saving image to: " << output_path << "\n";
            img.savePNG(output_path);
        } 
        else {
            std::cout << "Volume processing not yet implemented.\n";
        }

        std::cout << "Processing complete!\n";
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
<<<<<<< HEAD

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
=======
>>>>>>> origin/main
}
