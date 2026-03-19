#include "Filters/volume_filters/MedianBlur3D.h"
#include "Filters/volume_filters/VolumeGaussianBlurFilter.h"
#include "Image/Image.h"
#include "Volume/Volume.h"

#include <chrono>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Config {
    // Use doubling steps by default so neighboring x-values are evenly spaced
    // in log space, which makes the scaling trend easier to read.
    std::vector<int> sizes{2, 4, 8, 16, 32};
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
                << "  --sizes 2,4,8,16,32\n"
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

struct IndexedSlice {
    int index = 0;
    std::filesystem::path path;
};

std::string formatDouble(double value, int decimals)
{
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.*f", decimals, value);
    return buffer;
}

std::string leftPadInt(std::size_t value, int width)
{
    std::string text = std::to_string(value);
    if (static_cast<int>(text.size()) >= width) {
        return text;
    }

    return std::string(width - static_cast<int>(text.size()), ' ') + text;
}

void insertSortedByIndex(std::vector<IndexedSlice>& slices, IndexedSlice slice)
{
    auto it = slices.begin();
    while (it != slices.end() && it->index < slice.index) {
        ++it;
    }
    slices.insert(it, std::move(slice));
}

std::vector<IndexedSlice> discoverVolumeFiles(const std::string& prefix, const std::string& extension)
{
    const std::filesystem::path prefixPath(prefix);
    const std::filesystem::path directory =
        prefixPath.has_parent_path() ? prefixPath.parent_path() : std::filesystem::current_path();
    const std::string stemPrefix = prefixPath.filename().string();
    std::vector<IndexedSlice> slices;

    if (!std::filesystem::exists(directory)) {
        throw std::runtime_error("Volume directory does not exist: " + directory.string());
    }

    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        const auto& path = entry.path();
        if (path.extension() != ("." + extension)) {
            continue;
        }

        const std::string stem = path.stem().string();
        if (!stem.starts_with(stemPrefix)) {
            continue;
        }

        const std::string suffix = stem.substr(stemPrefix.size());
        if (suffix.empty()) {
            continue;
        }

        const bool numericSuffix = std::all_of(
            suffix.begin(),
            suffix.end(),
            [](unsigned char ch) { return std::isdigit(ch) != 0; }
        );
        if (!numericSuffix) {
            continue;
        }

        insertSortedByIndex(slices, {std::stoi(suffix), path});
    }

    if (slices.empty()) {
        throw std::runtime_error("No scan slices found for prefix: " + prefix);
    }

    return slices;
}

Volume loadVolume(const std::string& prefix, const std::string& extension)
{
    const std::vector<IndexedSlice> files = discoverVolumeFiles(prefix, extension);
    std::vector<Image> slices;
    slices.reserve(files.size());

    for (const auto& file : files) {
        slices.push_back(Image::loadPNG(file.path.string()));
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
                << formatDouble(gaussianSeconds, 9) << ','
                << formatDouble(medianSeconds, 9) << '\n';

            std::cout << "edge=" << leftPadInt(static_cast<std::size_t>(edgeLength), 3)
                      << " voxels=" << leftPadInt(totalVoxels, 7)
                      << " gaussian=" << formatDouble(gaussianSeconds, 6) << " s"
                      << " median=" << formatDouble(medianSeconds, 6) << " s\n";
        }

        std::cout << "\nWrote CSV to " << outputPath << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "blur3d_benchmark error: " << ex.what() << '\n';
        return 1;
    }
}
