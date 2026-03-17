#include "VolumeGaussianBlurFilter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

int clampIndex(int value, int low, int high)
{
    return std::max(low, std::min(value, high));
}

double gaussianWeight3D(int x, int y, int z, double sigma)
{
    double exponent = -(x * x + y * y + z * z) / (2.0 * sigma * sigma);
    return std::exp(exponent);
}

std::vector<double> buildKernel3D(int kernelSize, double sigma)
{
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: kernel size must be a positive odd number.");
    }

    if (sigma <= 0.0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: sigma must be positive.");
    }

    int radius = kernelSize / 2;
    std::vector<double> kernel(kernelSize * kernelSize * kernelSize, 0.0);

    double sum = 0.0;

    for (int dz = -radius; dz <= radius; ++dz) {
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                double weight = gaussianWeight3D(dx, dy, dz, sigma);

                int kz = dz + radius;
                int ky = dy + radius;
                int kx = dx + radius;

                int index = kz * kernelSize * kernelSize + ky * kernelSize + kx;
                kernel[index] = weight;
                sum += weight;
            }
        }
    }

    // normalize
    for (double& value : kernel) {
        value /= sum;
    }

    return kernel;
}

int kernelIndex(int x, int y, int z, int kernelSize)
{
    return z * kernelSize * kernelSize + y * kernelSize + x;
}

} // namespace


// ✅ 构造函数（修复点）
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

void VolumeGaussianBlurFilter::apply(Volume& volume)
{
    if (volume.empty()) {
        throw std::runtime_error("VolumeGaussianBlurFilter: volume is empty.");
    }

    int width = volume.width();
    int height = volume.height();
    int depth = volume.depth();

    int channels = volume.slice(0).channels();

    int kSize = kernelSize_;
    int radius = kSize / 2;

    std::vector<double> kernel = buildKernel3D(kSize, sigma_);

    // copy volume
    std::vector<Image> outputSlices;
    outputSlices.reserve(depth);
    for (int z = 0; z < depth; ++z) {
        outputSlices.push_back(volume.slice(z));
    }
    Volume output(outputSlices);

    // convolution
    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                for (int c = 0; c < channels; ++c) {
                    double sum = 0.0;

                    for (int dz = -radius; dz <= radius; ++dz) {
                        for (int dy = -radius; dy <= radius; ++dy) {
                            for (int dx = -radius; dx <= radius; ++dx) {

                                int nx = clampIndex(x + dx, 0, width - 1);
                                int ny = clampIndex(y + dy, 0, height - 1);
                                int nz = clampIndex(z + dz, 0, depth - 1);

                                int kx = dx + radius;
                                int ky = dy + radius;
                                int kz = dz + radius;

                                double weight = kernel[kernelIndex(kx, ky, kz, kSize)];
                                unsigned char voxel = volume.at(nx, ny, nz, c);

                                sum += weight * voxel;
                            }
                        }
                    }

                    sum = std::round(sum);
                    sum = std::clamp(sum, 0.0, 255.0);

                    output.at(x, y, z, c) = static_cast<unsigned char>(sum);
                }
            }
        }
    }

    volume = output;
}