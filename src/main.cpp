#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "Image/Image.h"
#include "Filters/Filter.h"
#include "Filters/colour/ThresholdFilter.h"
#include "Filters/colour/SaltPepperNoise.h"


int main(int argc, char* argv[]) {
    // Argument Validation
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <-i image | -d volume> [filters...] <output_image>\n";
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
                
                // Parse the mandatory <value>
                int value = std::stoi(argv[++i]); 
                
                // CHANGE 1: Use a std::string instead of the old enum
                std::string type = "HSV"; 

                // Peek at the NEXT argument to see if it's the optional <type>
                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    
                    // CHANGE 2: Just assign the string directly if it's valid
                    if (next_arg == "HSL" || next_arg == "HSV") {
                        type = next_arg; 
                        i++; // Consume the optional argument
                    }
                }

                // CHANGE 3: Make sure you are using ThresholdFilter, not Threshold
                filters.push_back(std::make_unique<ThresholdFilter>(value, type));
            }

            // --- GREYSCALE FILTER ---
            // else if (arg == "--greyscale" || arg == "-g") {
            //     filters.push_back(std::make_unique<Greyscale>());
            // }

            // --- BRIGHTNESS FILTER ---
            // else if (arg == "--brightness" || arg == "-b") { ... }

            // --- HISTOGRAM EQUALISATION ---
            // else if (arg == "--histogram" || arg == "-h") { ... }

            // --- BLUR FILTER ---
            // else if (arg == "--blur" || arg == "-r") { ... }

            // --- EDGE DETECTION ---
            // else if (arg == "--edge" || arg == "-e") { ... }

            // --- LAPLACIAN SHARPENING ---
            // else if (arg == "--sharpen" || arg == "-L") { ... }

            // --- EMBOSS FILTER ---
            // else if (arg == "--emboss" || arg == "-m") { ... }

            // --- SALT AND PEPPER NOISE ---
            else if (arg == "--saltpepper" || arg == "-n") {
                // Ensure there is actually another argument after the flag
                // and that we aren't accidentally reading the output filename (argc - 1)
                if (i + 1 >= argc - 1) {
                    throw std::invalid_argument("Salt and pepper filter requires an <amount> percentage.");
                }
                
                // Increment 'i' to consume the next argument, and parse it as a float
                float amount = std::stof(argv[++i]); 
                
                // Enforce logical bounds (0 to 100 percent)
                if (amount < 0.0f || amount > 100.0f) {
                    throw std::invalid_argument("Salt and pepper amount must be between 0 and 100.");
                }

                // Add it to our polymorphic filter pipeline
                filters.push_back(std::make_unique<SaltPepperFilter>(amount));
            }


            // ---------------------------------------------------------
            // VOLUME PROCESSING OPTIONS
            // ---------------------------------------------------------
            
            // else if (arg == "--first" || arg == "-f") { ... }
            // else if (arg == "--last" || arg == "-l") { ... }
            // else if (arg == "--extension" || arg == "-x") { ... }
            // else if (arg == "--slice" || arg == "-s") { ... }
            // else if (arg == "--projection" || arg == "-p") { ... }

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
            // Volume logic will go here
            std::cout << "Volume processing not yet implemented.\n";
        }

        std::cout << "Processing complete!\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}