#include "Filters/volume_filters/MedianBlur3D.h"
#include "Filters/volume_filters/VolumeGaussianBlurFilter.h"
#include "Image/Image.h"
#include "Volume/Volume.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Config {
    // Use a denser edge sweep so the log-log plots show more structure across
    // the limited 32x32x32 CT fixture, especially near the smaller crops.
    std::vector<int> sizes{4, 5, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32};
    int kernelSize = 3;
    float sigma = 1.0f;
    int repeats = 3;
    std::string volumePrefix = "Scans/TestVolume/vol";
    std::string volumeExtension = "png";
    std::string outputPath = "benchmarks/ct_blur/results/blur3d_runtime.csv";
};

std::vector<int> parseSizes(const std::string& text)
{
    std::vector<int> sizes;
    std::stringstream stream(text);
    std::string item;

    while (std::getline(stream, item, ',')) {
        if (!item.empty()) {
            sizes.push_back(std::stoi(item));
        }
    }

    if (sizes.empty()) {
        throw std::invalid_argument("At least one size is required.");
    }

    return sizes;
}

Config parseArgs(int argc, char** argv)
{
    Config config;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        auto requireValue = [&](const char* name) -> std::string {
            if (i + 1 >= argc) {
                throw std::invalid_argument(std::string("Missing value for ") + name);
            }
            return argv[++i];
        };

        if (arg == "--sizes") {
            config.sizes = parseSizes(requireValue("--sizes"));
        } else if (arg == "--kernel") {
            config.kernelSize = std::stoi(requireValue("--kernel"));
        } else if (arg == "--sigma") {
            config.sigma = std::stof(requireValue("--sigma"));
        } else if (arg == "--repeats") {
            config.repeats = std::stoi(requireValue("--repeats"));
        } else if (arg == "--volume-prefix") {
            config.volumePrefix = requireValue("--volume-prefix");
        } else if (arg == "--volume-ext") {
            config.volumeExtension = requireValue("--volume-ext");
        } else if (arg == "--output") {
            config.outputPath = requireValue("--output");
        } else if (arg == "--help") {
            std::cout
                << "Usage: blur3d_benchmark [options]\n"
                << "  --sizes 4,5,6,8,10,12,...,32\n"
                << "  --kernel 3\n"
                << "  --sigma 1.0\n"
                << "  --repeats 3\n"
                << "  --volume-prefix Scans/TestVolume/vol\n"
                << "  --volume-ext png\n"
                << "  --output benchmarks/ct_blur/results/blur3d_runtime.csv\n";
            std::exit(0);
        } else {
            throw std::invalid_argument("Unknown argument: " + arg);
        }
    }

    if (config.kernelSize <= 0 || config.kernelSize % 2 == 0) {
        throw std::invalid_argument("Kernel size must be a positive odd integer.");
    }
    if (config.sigma <= 0.0f) {
        throw std::invalid_argument("Sigma must be positive.");
    }
    if (config.repeats <= 0) {
        throw std::invalid_argument("Repeats must be positive.");
    }

    return config;
}

// Reuse the same naming rules as the CLI volume loader so the benchmark can
// point at existing scan stacks without requiring a new manifest format.
std::string getExistingFilePath(const std::string& prefix, const std::string& extension, int index)
{
    const std::string raw = prefix + std::to_string(index) + "." + extension;
    if (std::filesystem::exists(raw)) {
        return raw;
    }

    for (int pad = 2; pad <= 5; ++pad) {
        std::string number = std::to_string(index);
        if (static_cast<int>(number.size()) < pad) {
            number.insert(0, pad - static_cast<int>(number.size()), '0');
        }

        const std::string padded = prefix + number + "." + extension;
        if (std::filesystem::exists(padded)) {
            return padded;
        }
    }

    return "";
}

Volume loadVolume(const std::string& prefix, const std::string& extension)
{
    std::vector<Image> slices;
    int index = 0;
    std::string filePath = getExistingFilePath(prefix, extension, index);

    if (filePath.empty()) {
        index = 1;
        filePath = getExistingFilePath(prefix, extension, index);
    }

    while (!filePath.empty()) {
        slices.push_back(Image::loadPNG(filePath));
        ++index;
        filePath = getExistingFilePath(prefix, extension, index);
    }

    if (slices.empty()) {
        throw std::runtime_error("No scan slices found for prefix: " + prefix);
    }

    return Volume(std::move(slices));
}

// The bundled CT fixture is 32x32x32, so we benchmark centered cubic crops to
// compare both filters on the same real anatomy at increasing problem sizes.
Volume extractCenteredCube(const Volume& source, int edgeLength)
{
    if (edgeLength > source.width() || edgeLength > source.height() || edgeLength > source.depth()) {
        throw std::invalid_argument("Requested cube is larger than the loaded CT volume.");
    }

    const int startX = (source.width() - edgeLength) / 2;
    const int startY = (source.height() - edgeLength) / 2;
    const int startZ = (source.depth() - edgeLength) / 2;
    const int channels = source.slice(0).channels();

    std::vector<Image> slices;
    slices.reserve(edgeLength);

    for (int z = 0; z < edgeLength; ++z) {
        Image slice(edgeLength, edgeLength, channels);

        for (int y = 0; y < edgeLength; ++y) {
            for (int x = 0; x < edgeLength; ++x) {
                for (int c = 0; c < channels; ++c) {
                    slice.at(x, y, c) = source.at(startX + x, startY + y, startZ + z, c);
                }
            }
        }

        slices.push_back(std::move(slice));
    }

    return Volume(std::move(slices));
}

template <typename Filter>
double averageRuntimeSeconds(const Volume& source, Filter& filter, int repeats)
{
    using clock = std::chrono::steady_clock;

    // One warm-up run avoids overemphasizing first-use effects in the plot.
    Volume warmup = source;
    filter.apply(warmup);

    std::vector<double> durations;
    durations.reserve(repeats);

    for (int i = 0; i < repeats; ++i) {
        Volume sample = source;
        const auto start = clock::now();
        filter.apply(sample);
        const auto end = clock::now();
        durations.push_back(std::chrono::duration<double>(end - start).count());
    }

    const double total = std::accumulate(durations.begin(), durations.end(), 0.0);
    return total / static_cast<double>(durations.size());
}

} // namespace

int main(int argc, char** argv)
{
    try {
        const Config config = parseArgs(argc, argv);
        const Volume ctVolume = loadVolume(config.volumePrefix, config.volumeExtension);

        std::filesystem::path outputPath(config.outputPath);
        if (!outputPath.parent_path().empty()) {
            std::filesystem::create_directories(outputPath.parent_path());
        }

        std::ofstream csv(outputPath);
        if (!csv) {
            throw std::runtime_error("Failed to open output file: " + outputPath.string());
        }

        csv << "edge_length,total_voxels,gaussian_seconds,median_seconds\n";

        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Benchmarking 3D blur filters on CT scan cubes\n";
        std::cout << "loaded_volume=" << ctVolume.width() << "x" << ctVolume.height() << "x" << ctVolume.depth()
                  << ", kernel=" << config.kernelSize
                  << ", sigma=" << config.sigma
                  << ", repeats=" << config.repeats << "\n\n";

        for (int edgeLength : config.sizes) {
            const Volume cube = extractCenteredCube(ctVolume, edgeLength);
            const std::size_t totalVoxels =
                static_cast<std::size_t>(edgeLength) * edgeLength * edgeLength;

            VolumeGaussianBlurFilter gaussian(config.kernelSize, config.sigma);
            MedianBlur3D median(config.kernelSize);

            const double gaussianSeconds = averageRuntimeSeconds(cube, gaussian, config.repeats);
            const double medianSeconds = averageRuntimeSeconds(cube, median, config.repeats);

            csv << edgeLength << ','
                << totalVoxels << ','
                << std::setprecision(9) << gaussianSeconds << ','
                << std::setprecision(9) << medianSeconds << '\n';

            std::cout << "edge=" << std::setw(3) << edgeLength
                      << " voxels=" << std::setw(7) << totalVoxels
                      << " gaussian=" << std::setprecision(6) << gaussianSeconds << " s"
                      << " median=" << std::setprecision(6) << medianSeconds << " s\n";
        }

        std::cout << "\nWrote CSV to " << outputPath << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "blur3d_benchmark error: " << ex.what() << '\n';
        return 1;
    }
}
