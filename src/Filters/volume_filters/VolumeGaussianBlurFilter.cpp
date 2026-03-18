#include "VolumeGaussianBlurFilter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {


 //Clamp index to valid range using extend boundary handling.
int clampIndex(int value, int low, int high)
{
    return std::max(low, std::min(value, high));
}


//Build a normalized 1D Gaussian kernel.
//A 3D Gaussian filter is separable, so we can replace one full
// 3D convolution with three 1D convolutions along X, Y, and Z.
//This reduces the per-voxel complexity from O(K^3) to O(3K).
 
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

    for (int i = -radius; i <= radius; ++i) {
        double weight = std::exp(-(i * i) / (2.0 * sigma * sigma));
        kernel[i + radius] = weight;
        sum += weight;
    }

    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}


 //Create an empty volume with the same dimensions and channel count
 //as the input volume.
Volume createEmptyVolumeLike(const Volume& input)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();

    std::vector<Image> slices;
    slices.reserve(depth);

    for (int z = 0; z < depth; ++z) {
        std::vector<unsigned char> data(width * height * channels, 0);
        slices.emplace_back(width, height, channels, data);
    }

    return Volume(slices);
}


// Apply 1D Gaussian blur along the X axis.
 
Volume blurAlongX(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = createEmptyVolumeLike(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sum = 0.0;

                    for (int dx = -radius; dx <= radius; ++dx) {
                        int nx = clampIndex(x + dx, 0, width - 1);
                        double weight = kernel[dx + radius];
                        sum += weight * input.at(nx, y, z, c);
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


 //Apply 1D Gaussian blur along the Y axis.
Volume blurAlongY(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = createEmptyVolumeLike(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sum = 0.0;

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


 //Apply 1D Gaussian blur along the Z axis.
 
Volume blurAlongZ(const Volume& input, const std::vector<double>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;

    Volume output = createEmptyVolumeLike(input);

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sum = 0.0;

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

/**
 * Apply Gaussian blur to a 3D volume using separable filtering:
 * X pass -> Y pass -> Z pass.
 */
void VolumeGaussianBlurFilter::apply(Volume& volume)
{
    if (volume.empty()) {
        throw std::runtime_error("VolumeGaussianBlurFilter: volume is empty.");
    }

    std::vector<double> kernel = buildKernel1D(kernelSize_, sigma_);

    Volume tempX = blurAlongX(volume, kernel);
    Volume tempY = blurAlongY(tempX, kernel);
    Volume tempZ = blurAlongZ(tempY, kernel);

    volume = std::move(tempZ);
}