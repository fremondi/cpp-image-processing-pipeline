#include "VolumeGaussianBlurFilter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

//Clamp index to valid range (extend boundary condition).
int clampIndex(int value, int low, int high)
{
    return std::max(low, std::min(value, high));
}


//Build a 1D Gaussian kernel.
//Gaussian is separable, so a 3D Gaussian filter can be implemented
//as three consecutive 1D convolutions (X, Y, Z).
//This reduces complexity from O(K^3) to O(3K).
std::vector<double> buildKernel1D(int kernelSize, double sigma)
{
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: kernel size must be a positive odd number.");
    }

    if (sigma <= 0.0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: sigma must be positive.");
    }

    int radius = kernelSize / 2;
    std::vector<double> kernel(kernelSize, 0.0);

    double sum = 0.0;

    // Compute unnormalized Gaussian weights
    for (int i = -radius; i <= radius; ++i) {
        double weight = std::exp(-(i * i) / (2.0 * sigma * sigma));
        kernel[i + radius] = weight;
        sum += weight;
    }

    // Normalize kernel so that sum = 1
    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}


 //Create a deep copy of a volume.
 //Used for intermediate results between convolution passes.
 
Volume copyVolume(const Volume& volume)
{
    std::vector<Image> slices;
    slices.reserve(volume.depth());

    for (int z = 0; z < volume.depth(); ++z) {
        slices.push_back(volume.slice(z));
    }

    return Volume(slices);
}


 //Apply 1D Gaussian blur along X axis.
 //Only neighbors along X are considered.
 
Volume blurAlongX(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = copyVolume(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {

                    double sum = 0.0;

                    // Convolve along X
                    for (int dx = -radius; dx <= radius; ++dx) {
                        int nx = clampIndex(x + dx, 0, width - 1);
                        double weight = kernel[dx + radius];
                        sum += weight * input.at(nx, y, z, c);
                    }

                    // Round and clamp to valid pixel range
                    sum = std::round(sum);
                    sum = std::clamp(sum, 0.0, 255.0);

                    output.at(x, y, z, c) = static_cast<unsigned char>(sum);
                }
            }
        }
    }

    return output;
}


 //Apply 1D Gaussian blur along Y axis.
Volume blurAlongY(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = copyVolume(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {

                    double sum = 0.0;

                    // Convolve along Y
                    for (int dy = -radius; dy <= radius; ++dy) {
                        int ny = clampIndex(y + dy, 0, height - 1);
                        double weight = kernel[dy + radius];
                        sum += weight * input.at(x, ny, z, c);
                    }

                    sum = std::round(sum);
                    sum = std::clamp(sum, 0.0, 255.0);

                    output.at(x, y, z, c) = static_cast<unsigned char>(sum);
                }
            }
        }
    }

    return output;
}


 //Apply 1D Gaussian blur along Z axis.
 
Volume blurAlongZ(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = copyVolume(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {

                    double sum = 0.0;

                    // Convolve along Z
                    for (int dz = -radius; dz <= radius; ++dz) {
                        int nz = clampIndex(z + dz, 0, depth - 1);
                        double weight = kernel[dz + radius];
                        sum += weight * input.at(x, y, nz, c);
                    }

                    sum = std::round(sum);
                    sum = std::clamp(sum, 0.0, 255.0);

                    output.at(x, y, z, c) = static_cast<unsigned char>(sum);
                }
            }
        }
    }

    return output;
}

} // namespace



 //Constructor with validation.
 
VolumeGaussianBlurFilter::VolumeGaussianBlurFilter(int kernelSize, float sigma)
    : kernelSize_(kernelSize), sigma_(sigma)
{
    if (kernelSize_ <= 0 || kernelSize_ % 2 == 0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: kernel size must be a positive odd number.");
    }
    if (sigma_ <= 0.0f) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: sigma must be positive.");
    }
}

std::string VolumeGaussianBlurFilter::name() const
{
    return "VolumeGaussianBlur";
}


//Apply Gaussian blur to a 3D volume.
 void VolumeGaussianBlurFilter::apply(Volume& volume)
{
    if (volume.empty()) {
        throw std::runtime_error("VolumeGaussianBlurFilter: volume is empty.");
    }

    // Build 1D Gaussian kernel once
    std::vector<double> kernel = buildKernel1D(kernelSize_, sigma_);

    // Apply three separable passes
    Volume tempX = blurAlongX(volume, kernel);
    Volume tempY = blurAlongY(tempX, kernel);
    Volume tempZ = blurAlongZ(tempY, kernel);

    // Write final result back
    volume = tempZ;
}