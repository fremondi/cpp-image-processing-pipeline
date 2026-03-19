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

int runProjectionCommand(const std::string& executablePath,
                         const std::string& volumePrefix,
                         const std::string& projectionType,
                         const std::string& outputPath)
{
    const std::string command =
        "\"" + executablePath + "\" -d \"" + volumePrefix + "\" -p \"" + projectionType +
        "\" \"" + outputPath + "\"";

    return std::system(command.c_str());
}

void writeSlice(const std::filesystem::path& path,
                unsigned char topLeft,
                unsigned char topRight,
                unsigned char bottomLeft,
                unsigned char bottomRight)
{
    Image image(2, 2, 1);
    image.at(0, 0, 0) = topLeft;
    image.at(1, 0, 0) = topRight;
    image.at(0, 1, 0) = bottomLeft;
    image.at(1, 1, 0) = bottomRight;
    image.savePNG(path.string());
}

void createProjectionTestVolume(const std::filesystem::path& volumeDir)
{
    std::filesystem::create_directories(volumeDir);

    writeSlice(volumeDir / "vol000.png", 0, 10, 255, 0);
    writeSlice(volumeDir / "vol001.png", 0, 20, 0, 255);
    writeSlice(volumeDir / "vol002.png", 255, 30, 0, 255);
}

void verifyOutput(const Image& output,
                  unsigned char topLeft,
                  unsigned char topRight,
                  unsigned char bottomLeft,
                  unsigned char bottomRight)
{
    assert(output.width() == 2);
    assert(output.height() == 2);
    assert(output.channels() == 1);

    assert(output.at(0, 0, 0) == topLeft);
    assert(output.at(1, 0, 0) == topRight);
    assert(output.at(0, 1, 0) == bottomLeft);
    assert(output.at(1, 1, 0) == bottomRight);
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0]
                  << " <apimagefilters_executable> <scratch_directory>\n";
        return 1;
    }

    const std::filesystem::path executablePath = argv[1];
    const std::filesystem::path scratchDirectory = argv[2];
    const std::filesystem::path testDirectory = scratchDirectory / "projection_cli_validation";
    const std::filesystem::path volumeDirectory = testDirectory / "volume";
    const std::filesystem::path meanOutputPath = testDirectory / "mean_output.png";
    const std::filesystem::path medianOutputPath = testDirectory / "median_output.png";

    std::filesystem::remove_all(testDirectory);
    std::filesystem::create_directories(testDirectory);
    createProjectionTestVolume(volumeDirectory);

    const std::string volumePrefix = (volumeDirectory / "vol").string();

    if (runProjectionCommand(executablePath.string(), volumePrefix, "meanAIP", meanOutputPath.string()) != 0) {
        std::cerr << "meanAIP CLI command failed.\n";
        return 1;
    }

    if (runProjectionCommand(executablePath.string(), volumePrefix, "medianAIP", medianOutputPath.string()) != 0) {
        std::cerr << "medianAIP CLI command failed.\n";
        return 1;
    }

    if (!std::filesystem::exists(meanOutputPath) || !std::filesystem::exists(medianOutputPath)) {
        std::cerr << "Projection CLI command did not produce the expected output files.\n";
        return 1;
    }

    const Image meanOutput = Image::loadPNG(meanOutputPath.string());
    const Image medianOutput = Image::loadPNG(medianOutputPath.string());

    verifyOutput(meanOutput, 85, 20, 85, 170);
    verifyOutput(medianOutput, 0, 20, 0, 255);
    assert(meanOutput.at(0, 0, 0) != medianOutput.at(0, 0, 0));

    std::cout << "CLI meanAIP and medianAIP outputs verified.\n";
    return 0;
}
