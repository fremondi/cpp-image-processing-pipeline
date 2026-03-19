// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "VolumeGaussianBlurFilter.h"
#include "Utils/Simd.h"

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
 
std::vector<float> buildKernel1D(int kernelSize, float sigma)
{
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: kernel size must be a positive odd number.");
    }

    if (sigma <= 0.0) {
        throw std::invalid_argument("VolumeGaussianBlurFilter: sigma must be positive.");
    }

    int radius = kernelSize / 2;
    std::vector<float> kernel(kernelSize, 0.0f);

    float sum = 0.0f;

    for (int i = -radius; i <= radius; ++i) {
        const float distance = static_cast<float>(i);
        const float weight = std::exp(-(distance * distance) / (2.0f * sigma * sigma));
        kernel[i + radius] = weight;
        sum += weight;
    }

    for (float& value : kernel) {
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

    return Volume(std::move(slices));
}


// Apply 1D Gaussian blur along the X axis.

void blurAlongX(const Volume& input, Volume& output, const std::vector<float>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;
    const int rowStride = width * channels;

    for (int z = 0; z < depth; ++z) {
        const unsigned char* srcSlice = input.slice(z).data();
        unsigned char* dstSlice = output.slice(z).data();
        for (int y = 0; y < height; ++y) {
            const int rowBase = y * rowStride;
            for (int x = 0; x < width; ++x) {
                const int pixelBase = rowBase + x * channels;
                const bool needsClampX = x < radius || x >= width - radius;
                for (int c = 0; c < channels; ++c) {
                    float sum = 0.0f;

                    if (needsClampX) {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dx = kernelIndex - radius;
                            const int nx = clampIndex(x + dx, 0, width - 1);
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlice[rowBase + nx * channels + c]);
                        }
                    } else {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dx = kernelIndex - radius;
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlice[rowBase + (x + dx) * channels + c]);
                        }
                    }

                    const int value = std::clamp(
                        static_cast<int>(std::round(sum)),
                        0,
                        255
                    );
                    dstSlice[pixelBase + c] = static_cast<unsigned char>(value);
                }
            }
        }
    }
}


 //Apply 1D Gaussian blur along the Y axis.
void blurAlongY(const Volume& input, Volume& output, const std::vector<float>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;
    const int rowStride = width * channels;

    for (int z = 0; z < depth; ++z) {
        const unsigned char* srcSlice = input.slice(z).data();
        unsigned char* dstSlice = output.slice(z).data();
        for (int y = 0; y < height; ++y) {
            const bool needsClampY = y < radius || y >= height - radius;
            for (int x = 0; x < width; ++x) {
                const int pixelBase = (y * width + x) * channels;
                for (int c = 0; c < channels; ++c) {
                    float sum = 0.0f;

                    if (needsClampY) {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dy = kernelIndex - radius;
                            const int ny = clampIndex(y + dy, 0, height - 1);
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlice[ny * rowStride + x * channels + c]);
                        }
                    } else {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dy = kernelIndex - radius;
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlice[(y + dy) * rowStride + x * channels + c]);
                        }
                    }

                    const int value = std::clamp(
                        static_cast<int>(std::round(sum)),
                        0,
                        255
                    );
                    dstSlice[pixelBase + c] = static_cast<unsigned char>(value);
                }
            }
        }
    }
}


 //Apply 1D Gaussian blur along the Z axis.

void blurAlongZ(const Volume& input, Volume& output, const std::vector<float>& kernel)
{
    int width = input.width();
    int height = input.height();
    int depth = input.depth();
    int channels = input.slice(0).channels();
    int radius = static_cast<int>(kernel.size()) / 2;
    const int rowStride = width * channels;
    std::vector<const unsigned char*> srcSlices;
    srcSlices.reserve(depth);
    for (int z = 0; z < depth; ++z) {
        srcSlices.push_back(input.slice(z).data());
    }

    for (int z = 0; z < depth; ++z) {
        unsigned char* dstSlice = output.slice(z).data();
        const bool needsClampZ = z < radius || z >= depth - radius;
        for (int y = 0; y < height; ++y) {
            const int rowBase = y * rowStride;
            for (int x = 0; x < width; ++x) {
                const int pixelBase = rowBase + x * channels;
                for (int c = 0; c < channels; ++c) {
                    float sum = 0.0f;

                    if (needsClampZ) {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dz = kernelIndex - radius;
                            const int nz = clampIndex(z + dz, 0, depth - 1);
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlices[nz][pixelBase + c]);
                        }
                    } else {
                        AP_OMP_SIMD_REDUCTION_PLUS(sum)
                        for (int kernelIndex = 0; kernelIndex < static_cast<int>(kernel.size()); ++kernelIndex) {
                            const int dz = kernelIndex - radius;
                            sum += kernel[kernelIndex] *
                                   static_cast<float>(srcSlices[z + dz][pixelBase + c]);
                        }
                    }

                    const int value = std::clamp(
                        static_cast<int>(std::round(sum)),
                        0,
                        255
                    );
                    dstSlice[pixelBase + c] = static_cast<unsigned char>(value);
                }
            }
        }
    }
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

    std::vector<float> kernel = buildKernel1D(kernelSize_, sigma_);
    Volume tempA = createEmptyVolumeLike(volume);
    Volume tempB = createEmptyVolumeLike(volume);

    blurAlongX(volume, tempA, kernel);
    blurAlongY(tempA, tempB, kernel);
    blurAlongZ(tempB, tempA, kernel);

    volume = std::move(tempA);
}
