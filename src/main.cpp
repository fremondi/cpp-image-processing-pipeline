#include "stb_image.h"
#include "stb_image_write.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <filesystem>
#include "Image/Image.h"
#include "Volume/Volume.h"
#include "Filters/Filter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Filters/colour_correction/SaltPepperNoise.h"
#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Filters/colour_correction/HistogramFilter.h"
#include "Filters/volume_filters/MedianBlur3D.h"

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

        // 2D Image Pipeline State
        std::vector<std::unique_ptr<Filter>> filters;

        // 3D Volume Pipeline State
        int vol_first = -1;
        int vol_last = -1;
        std::string vol_ext = "png";
        
        std::unique_ptr<VolumeFilter> vol_blur = nullptr;
        
        std::string process_type = ""; // "slice" or "projection"
        std::string slice_plane = "";
        int slice_constant = -1;
        std::string proj_type = "";

        for (int i = 3; i < argc - 1; ++i) {
            std::string arg = argv[i];

            // ---------------------------------------------------------
            // SHARED / OVERLAPPING OPTIONS
            // ---------------------------------------------------------
            if (arg == "--blur" || arg == "-r") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Blur requires <type> and <size>.");
                std::string type = argv[++i]; 
                int size = std::stoi(argv[++i]); 
                
                // Optional standard deviation for Gaussian
                // float stdev = 0.0f;
                // if (type == "Gaussian" && i + 1 < argc - 1 && argv[i + 1][0] != '-') {
                //     stdev = std::stof(argv[++i]);
                // }
                
                // Route to the correct filter type based on the input flag
                if (is_volume) {
                    if (type == "Median") {
                        vol_blur = std::make_unique<MedianBlur3D>(size);
                    } else {
                        std::cout << "Warning: Volume blur type '" << type << "' not yet implemented.\n";
                    }
                } else {
                    std::cout << "Warning: 2D Blur filter parsed but not yet implemented.\n";
                }
            }

            // ---------------------------------------------------------
            // IMAGE PROCESSING FILTERS
            // ---------------------------------------------------------
            else if (arg == "--threshold" || arg == "-t") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Threshold requires a <value>.");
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
            else if (arg == "--saltpepper" || arg == "-n") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("SaltPepper requires <amount>.");
                float amount = std::stof(argv[++i]); 
                if (amount < 0.0f || amount > 100.0f) throw std::invalid_argument("Amount must be 0-100.");
                filters.push_back(std::make_unique<SaltPepperFilter>(amount));
            }
            else if (arg == "--greyscale" || arg == "-g") {
                std::cout << "Warning: Greyscale parsed but not yet hooked up to command line.\n";
            }
            else if (arg == "--brightness" || arg == "-b") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Brightness requires a <value>.");
                i++; // Consume value
                std::cout << "Warning: Brightness parsed but not yet implemented.\n";
            }
            else if (arg == "--histogram" || arg == "-h") {
                std::string type = "HSV";
                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    if (next_arg == "HSV" || next_arg == "HSL") {
                        type = next_arg; i++;
                    }
                }
                filters.push_back(std::make_unique<HistogramFilter>(type));
            }
            else if (arg == "--edge" || arg == "-e") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Edge requires a <type>.");
                i++; std::cout << "Warning: Edge Detection not yet implemented.\n";
            }
            else if (arg == "--sharpen" || arg == "-L") {
                std::cout << "Warning: Sharpen not yet implemented.\n";
            }
            else if (arg == "--emboss" || arg == "-m") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Emboss requires <strength> and <direction>.");
                i += 2; 
                if (i + 1 < argc - 1) {
                    std::string next_arg = argv[i + 1];
                    if (next_arg == "HSV" || next_arg == "HSL") i++;
                }
                std::cout << "Warning: Emboss not yet implemented.\n";
            }

            // ---------------------------------------------------------
            // VOLUME PROCESSING OPTIONS
            // ---------------------------------------------------------
            else if (arg == "--first" || arg == "-f") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --first requires an <index>.");
                vol_first = std::stoi(argv[++i]);
            }
            else if (arg == "--last" || arg == "-l") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --last requires an <index>.");
                vol_last = std::stoi(argv[++i]);
            }
            else if (arg == "--extension" || arg == "-x") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --extension requires an <ext>.");
                vol_ext = argv[++i];
                // Strip leading dot if user provided one
                if (!vol_ext.empty() && vol_ext[0] == '.') vol_ext = vol_ext.substr(1);
            }
            else if (arg == "--slice" || arg == "-s") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Volume --slice requires <plane> and <constant>.");
                process_type = "slice";
                slice_plane = argv[++i];
                slice_constant = std::stoi(argv[++i]);
            }
            else if (arg == "--projection" || arg == "-p") {
                if (i + 1 >= argc - 1) throw std::invalid_argument("Volume --projection requires a <type>.");
                process_type = "projection";
                proj_type = argv[++i];
            }
            else {
                throw std::invalid_argument("Unknown command line option: " + arg);
            }
        }

        // =====================================================================
        // EXECUTION
        // =====================================================================
        
        // --- 2D IMAGE LOGIC ---
        if (!is_volume) {
            std::cout << "Loading image: " << input_path << "\n";
            Image img = Image::loadPNG(input_path);

            for (const auto& filter : filters) {
                std::cout << "Applying " << filter->name() << "...\n";
                filter->apply(img);
            }

            std::cout << "Saving image to: " << output_path << "\n";
            img.savePNG(output_path);
        } 
        
        // --- 3D VOLUME LOGIC ---
        else {
            if (process_type.empty()) {
                throw std::invalid_argument("Volume processing requires either a --slice or --projection option.");
            }

            std::vector<Image> slices;
            std::cout << "Loading volume from: " << input_path << " ...\n";

            // If bounds aren't given, start at 1 and keep reading until files stop existing
            if (vol_first == -1 || vol_last == -1) {
                int index = 0;
                while (true) {
                    // 1. Convert index to string
                    std::string num_str = std::to_string(index);
                    
                    // 2. Pad with leading zeros until it's 3 characters long
                    while (num_str.length() < 3) {
                        num_str = "0" + num_str;
                    }
                    
                    // 3. Assemble the final path
                    std::string file_path = input_path + num_str + "." + vol_ext;

                    if (!std::filesystem::exists(file_path)) {
                        break; 
                    }
                    slices.push_back(Image::loadPNG(file_path));
                    index++;
                }
                if (slices.empty()) {
                    throw std::runtime_error("No files found matching pattern: " + input_path + "XXX." + vol_ext);
                }
            } 
            // If explicit bounds are given, read exactly that range
            else {
                for (int i = vol_first; i <= vol_last; ++i) {
                    std::string num_str = std::to_string(i);
                    while (num_str.length() < 3) {
                        num_str = "0" + num_str;
                    }
                    std::string file_path = input_path + num_str + "." + vol_ext;
                    
                    slices.push_back(Image::loadPNG(file_path));
                }
            }

            Volume vol(std::move(slices));
            std::cout << "Loaded volume: " << vol.width() << "x" << vol.height() << "x" << vol.depth() << "\n";

            // Apply 3D Blur Filter (if requested)
            if (vol_blur) {
                std::cout << "Applying " << vol_blur->name() << " to volume...\n";
                vol_blur->apply(vol);
            }

            Image result_img;

            // Apply Data Extraction
            if (process_type == "slice") {
                std::cout << "Extracting slice " << slice_plane << " at index " << slice_constant << "...\n";
                if (slice_plane == "XZ") {
                    result_img = vol.sliceXZ(slice_constant);
                } else if (slice_plane == "YZ") {
                    result_img = vol.sliceYZ(slice_constant);
                } else {
                    throw std::invalid_argument("Invalid slice plane. Must be 'XZ' or 'YZ'.");
                }
            } 
            else if (process_type == "projection") {
                std::cout << "Warning: " << proj_type << " projection not yet implemented. Cannot save output.\n";
                return 1;
            }

            std::cout << "Saving resulting slice to: " << output_path << "\n";
            result_img.savePNG(output_path);
        }

        std::cout << "Processing complete!\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}