// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <stdexcept>
#include <filesystem>

#include "Image/Image.h"
#include "Volume/Volume.h"
#include "Filters/Filter.h"
#include "Filters/volume_filters/VolumeFilter.h"
#include "Filters/volume_filters/MedianBlur3D.h"
#include "Filters/volume_filters/VolumeGaussianBlurFilter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Filters/colour_correction/SaltPepperNoise.h"
#include "Filters/colour_correction/GreyscaleFilter.h"
#include "Filters/colour_correction/HistogramFilter.h"
#include "Filters/edge/EdgeDetectionFilter.h"
#include "Filters/colour_correction/BrightnessFilter.h"
#include "Filters/blur/BoxBlurFilter.h"
#include "Filters/blur/GaussianBlurFilter.h"
#include "Filters/blur/MedianBlurFilter.h"
#include "Filters/emboss/EmbossFilter.h"
#include "Filters/sharpening/SharpenFilter.h"
#include "Projection/projections/MIPProjection.h"
#include "Projection/projections/MinIPProjection.h"
#include "Projection/projections/AIPProjection.h"
#include "Projection/projections/MedianAIPProjection.h"
#include "Slice/Slices.h"
#include "Slice/slices/XZSlice.h"
#include "Slice/slices/YZSlice.h"

namespace {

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

void runFilterExamples()
{
    Image gracehopperImg = Image::loadPNG("../Images/gracehopper.png");
    GreyscaleFilter greyscale;
    greyscale.apply(gracehopperImg);
    gracehopperImg.savePNG("gracehopper_greyscale.png");
    std::cout << "Saved greyscale image\n";

    Image brightenedGracehopper = Image::loadPNG("../Images/gracehopper.png");
    BrightnessFilter brighten(25);
    brighten.apply(brightenedGracehopper);
    brightenedGracehopper.savePNG("gracehopper_brightness.png");
    std::cout << "Saved brightness-adjusted image\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--run-examples") {
        try {
            runFilterExamples();
            return 0;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
            return 1;
        }
    }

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
        } else if (input_flag == "-i") {
            is_volume = false;
        } else {
            // RESTORED: Hard fail on invalid primary flag
            throw std::invalid_argument("First option must be '-i' or '-d'.");
        }

        std::vector<std::unique_ptr<Filter>> filters;

        int vol_first = -1;
        int vol_last = -1;
        std::string vol_ext = "png";
        
        std::unique_ptr<VolumeFilter> vol_blur = nullptr;
        
        std::string process_type = ""; 
        std::string slice_plane = "";
        int slice_constant = -1;
        std::string proj_type = "";
        int proj_start = -1;
        int proj_end = -1;

        for (int i = 3; i < argc - 1; ++i) {
            std::string arg = argv[i];

            if (arg == "--blur" || arg == "-r") {
                if (i + 2 >= argc - 1) throw std::invalid_argument("Blur requires <type> and <size>.");
                std::string type = argv[++i]; 
                int size = std::stoi(argv[++i]); 
                
                float stdev = 2.0f;
                if (type == "Gaussian" && i + 1 < argc - 1 && argv[i + 1][0] != '-') {
                    try {
                        stdev = std::stof(argv[i + 1]);
                        i++;
                    } catch (...) { }
                }
                
                if (is_volume) {
                    if (type == "Median") {
                        vol_blur = std::make_unique<MedianBlur3D>(size);
                    } else if (type == "Gaussian") {
                        vol_blur = std::make_unique<VolumeGaussianBlurFilter>(size, stdev);
                    } else {
                        throw std::invalid_argument("Volume blur type '" + type + "' not yet implemented.");
                    }
                } else {
                    if (type == "Box") {
                        filters.push_back(std::make_unique<BoxBlurFilter>(size));
                    } else if (type == "Median") {
                        filters.push_back(std::make_unique<MedianBlurFilter>(size));
                    } else if (type == "Gaussian") {
                        filters.push_back(std::make_unique<GaussianBlurFilter>(size, stdev));
                    } else {
                        throw std::invalid_argument("2D blur type '" + type + "' not recognized.");
                    }
                }
            }
            else if (arg == "--threshold" || arg == "-t") {
                if (i + 1 < argc - 1) {
                    int value = std::stoi(argv[++i]); 
                    std::string type = "HSV"; 
                    if (i + 1 < argc - 1) {
                        std::string next_arg = argv[i + 1];
                        if (next_arg == "HSL" || next_arg == "HSV") {
                            type = next_arg; i++; 
                        }
                    }
                    filters.push_back(std::make_unique<ThresholdFilter>(value, type));
                } else {
                    throw std::invalid_argument("Threshold requires a <value>.");
                }
            }
            else if (arg == "--saltpepper" || arg == "-n") {
                if (i + 1 < argc - 1) {
                    float amount = std::stof(argv[++i]); 
                    filters.push_back(std::make_unique<SaltPepperFilter>(amount));
                } else {
                    throw std::invalid_argument("Salt and pepper noise requires an <amount>.");
                }
            }
            else if (arg == "--greyscale" || arg == "-g") {
                filters.push_back(std::make_unique<GreyscaleFilter>());
            }
            else if (arg == "--brightness" || arg == "-b") {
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
                std::string type = argv[++i];
                filters.push_back(std::make_unique<EdgeDetectionFilter>(type));
            }
            else if (arg == "--sharpen" || arg == "-L") {
                filters.push_back(std::make_unique<SharpenFilter>());
            }
            else if (arg == "--emboss" || arg == "-m") {
                if (i + 2 < argc - 1) {
                    float strength = std::stof(argv[++i]); 
                    std::string direction = argv[++i]; 
                    
                    std::string colour_space = "HSV"; 
                    if (i + 1 < argc - 1) {
                        std::string next_arg = argv[i + 1];
                        if (next_arg == "HSV" || next_arg == "HSL") {
                            colour_space = next_arg;
                            i++; 
                        }
                    }
                    filters.push_back(std::make_unique<EmbossFilter>(strength, direction, colour_space));
                } else {
                    throw std::invalid_argument("Emboss requires <strength> and <direction>.");
                }
            }
            else if (arg == "--first" || arg == "-f") {
                if (i + 1 < argc - 1) vol_first = std::stoi(argv[++i]);
            }
            else if (arg == "--last" || arg == "-l") {
                if (i + 1 < argc - 1) vol_last = std::stoi(argv[++i]);
            }
            else if (arg == "--extension" || arg == "-x") {
                if (i + 1 < argc - 1) {
                    vol_ext = argv[++i];
                    if (!vol_ext.empty() && vol_ext[0] == '.') vol_ext = vol_ext.substr(1);
                }
            }
            else if (arg == "--slice" || arg == "-s") {
                if (i + 2 < argc - 1) {
                    process_type = "slice";
                    slice_plane = argv[++i];
                    slice_constant = std::stoi(argv[++i]);
                } else {
                    throw std::invalid_argument("Slice requires <plane> and <constant>.");
                }
            }
            else if (arg == "--projection" || arg == "-p") {
                if (i + 1 < argc - 1) {
                    process_type = "projection";
                    proj_type = argv[++i];

                    if (i + 2 < argc - 1 && argv[i + 1][0] != '-' && argv[i + 2][0] != '-') {
                        try {
                            proj_start = std::stoi(argv[i + 1]);
                            proj_end   = std::stoi(argv[i + 2]);
                            i += 2;
                        } catch (...) {}
                    }
                } else {
                    throw std::invalid_argument("Projection requires a <type>.");
                }
            }
            else {
                // RESTORED: Throw on unknown argument instead of warning and proceeding
                throw std::invalid_argument("Unknown command line option '" + arg + "'.");
            }
        }

        // =====================================================================
        // EXECUTION
        // =====================================================================
        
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
        else {
            // RESTORED: Throw if volume processing mode wasn't selected
            if (process_type.empty()) {
                throw std::invalid_argument("Volume processing requires either --slice or --projection.");
            }

            std::vector<Image> slices;
            std::cout << "Loading volume from: " << input_path << " ...\n";

            auto getExistingFilePath = [&](int idx) -> std::string {
                std::string num_str = std::to_string(idx);
                
                std::string path = input_path + num_str + "." + vol_ext;
                if (std::filesystem::exists(path)) return path;

                for (int pad = 2; pad <= 5; ++pad) {
                    std::string padded_num = num_str;
                    if (padded_num.length() < pad) {
                        padded_num.insert(0, pad - padded_num.length(), '0');
                    }
                    path = input_path + padded_num + "." + vol_ext;
                    if (std::filesystem::exists(path)) return path;
                }
                
                return ""; 
            };

            if (vol_first == -1 || vol_last == -1) {
                // Derive the directory and filename prefix from input_path.
                // e.g. "Scans/fracture/granite1_" -> dir="Scans/fracture/", prefix="granite1_"
                std::filesystem::path inputFsPath(input_path);
                std::filesystem::path dir = inputFsPath.parent_path();
                std::string prefix = inputFsPath.filename().string();

                if (dir.empty()) dir = ".";

                std::vector<std::string> matched;
                for (const auto& entry : std::filesystem::directory_iterator(dir)) {
                    if (!entry.is_regular_file()) continue;
                    std::string fname = entry.path().filename().string();
                    // Match files that start with the prefix and end with the extension
                    if (fname.size() > prefix.size() + 1 + vol_ext.size() &&
                        fname.substr(0, prefix.size()) == prefix &&
                        fname.substr(fname.size() - vol_ext.size()) == vol_ext) {
                        matched.push_back(entry.path().string());
                    }
                }
                // Insertion sort to order slices by filename
                for (std::size_t i = 1; i < matched.size(); ++i) {
                    std::string key = matched[i];
                    std::size_t j = i;
                    while (j > 0 && matched[j - 1] > key) {
                        matched[j] = matched[j - 1];
                        --j;
                    }
                    matched[j] = key;
                }
                for (const auto& p : matched) {
                    slices.push_back(Image::loadPNG(p));
                }
            } else {
                for (int i = vol_first; i <= vol_last; ++i) {
                    std::string file_path = getExistingFilePath(i);
                    if (!file_path.empty()) {
                        slices.push_back(Image::loadPNG(file_path));
                    } else {
                        // Keep warning here, but error out later if NO files load
                        std::cerr << "Warning: Expected file for volume index " << i << " not found.\n";
                    }
                }
            }
            
            // RESTORED: Hard fail if no slices were loaded (no more dummy files)
            if (slices.empty()) {
                throw std::runtime_error("No files found for volume path: " + input_path);
            }

            Volume vol(std::move(slices));
            std::cout << "Loaded volume: " << vol.width() << "x" << vol.height() << "x" << vol.depth() << "\n";

            if (vol_blur) {
                std::cout << "Applying " << vol_blur->name() << " to volume...\n";
                vol_blur->apply(vol);
            }

            Image result_img(1, 1, 1); // Placeholder, will be overwritten 

            if (process_type == "slice") {
                std::cout << "Extracting slice " << slice_plane << " at coordinate " << slice_constant << "...\n";
                std::unique_ptr<Slice> slicer;
                if (slice_plane == "XZ") {
                    slicer = std::make_unique<XZSlice>(slice_constant);
                } else if (slice_plane == "YZ") {
                    slicer = std::make_unique<YZSlice>(slice_constant);
                } else {
                    throw std::invalid_argument("Unknown slice plane: " + slice_plane + ". Use XZ or YZ.");
                }
                result_img = slicer->compute(vol);
            }
            else if (process_type == "projection") {
                std::cout << "Applying " << proj_type << " projection...\n";

                std::unique_ptr<Projection> proj = nullptr;

                if (proj_type == "MIP") {
                    proj = std::make_unique<MIPProjection>(proj_start, proj_end);
                } else if (proj_type == "MinIP") {
                    proj = std::make_unique<MinIPProjection>(proj_start, proj_end);
                } else if (proj_type == "AIP" || proj_type == "meanAIP") {
                    proj = std::make_unique<AIPProjection>(proj_start, proj_end);
                } else if (proj_type == "medianAIP") {
                    proj = std::make_unique<MedianAIPProjection>(proj_start, proj_end);
                } else {
                    // RESTORED: Throw on invalid projection instead of fallback
                    throw std::invalid_argument("Unknown projection type '" + proj_type + "'.");
                }

                if (proj) {
                    // RESTORED: Let exceptions from apply() propagate up naturally
                    result_img = proj->apply(vol);
                }
            }

            for (const auto& filter : filters) {
                std::cout << "Applying 2D filter to volume output...\n";
                filter->apply(result_img);
            }

            std::cout << "Saving resulting slice to: " << output_path << "\n";
            result_img.savePNG(output_path);
        }

        std::cout << "Processing complete!\n";
        return 0;

    } catch (const std::exception& e) {
        // RESTORED: Return an actual error code so CLI environments recognize the failure
        std::cerr << "Error: " << e.what() << "\n";
        return 1; 
    }

    return 0;
}