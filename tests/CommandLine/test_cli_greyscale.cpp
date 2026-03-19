// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Image/Image.h"

#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

namespace {

int runGreyscaleCommand(const std::string& executablePath,
                        const std::string& inputPath,
                        const std::string& outputPath)
{
    const std::string command =
        "\"" + executablePath + "\" -i \"" + inputPath + "\" -g \"" + outputPath + "\"";

    return std::system(command.c_str());
}

void verifyGreyscaleOutput(const Image& input, const Image& output)
{
    assert(output.width() == input.width());
    assert(output.height() == input.height());
    assert(output.channels() == 1);

    bool foundConvertedPixel = false;

    for (int y = 0; y < output.height(); ++y) {
        for (int x = 0; x < output.width(); ++x) {
            const unsigned char grey = output.at(x, y, 0);

            if (input.channels() >= 3) {
                const unsigned char inputR = input.at(x, y, 0);
                const unsigned char inputG = input.at(x, y, 1);
                const unsigned char inputB = input.at(x, y, 2);

                const unsigned char expected = static_cast<unsigned char>(
                    0.2126f * inputR +
                    0.7152f * inputG +
                    0.0722f * inputB
                );

                assert(grey == expected);

                if (inputR != inputG || inputG != inputB) {
                    foundConvertedPixel = true;
                }
            }
        }
    }

    assert(foundConvertedPixel);
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0]
                  << " <apimagefilters_executable> <input_png> <output_png>\n";
        return 1;
    }

    const std::string executablePath = argv[1];
    const std::string inputPath = argv[2];
    const std::string outputPath = argv[3];

    std::filesystem::remove(outputPath);

    if (runGreyscaleCommand(executablePath, inputPath, outputPath) != 0) {
        std::cerr << "Greyscale CLI command failed.\n";
        return 1;
    }

    if (!std::filesystem::exists(outputPath)) {
        std::cerr << "Greyscale CLI command did not produce an output file.\n";
        return 1;
    }

    const Image input = Image::loadPNG(inputPath);
    const Image output = Image::loadPNG(outputPath);

    verifyGreyscaleOutput(input, output);

    std::cout << "CLI greyscale output verified.\n";
    return 0;
}
