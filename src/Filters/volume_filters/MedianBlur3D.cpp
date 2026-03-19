// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Volume/Volume.h"
#include "Image/Image.h"
#include "Utils/hist_median.h"
#include "VolumeFilter.h"
#include "MedianBlur3D.h"

#include <array>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <utility>

MedianBlur3D::MedianBlur3D(int kernelSize) : kernelSize_(kernelSize) {
    // Enforce constraint: kernel size must be a positive odd integer
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("MedianBlur3D: Kernel size must be a positive odd integer.");
    }
}

void MedianBlur3D::apply(Volume& volume) {
    if (volume.empty()) {
        return;
    }

    int kSize = kernelSize();
    int offset = kSize / 2;
    
    // A 3D kernel has kSize^3 elements (e.g., a 3x3x3 kernel has 27 elements)
    int numElements = kSize * kSize * kSize;
    
    int width = volume.width();
    int height = volume.height();
    int depth = volume.depth();
    
    // Volume doesn't store channels natively, so we ask the first slice
    int channels = volume.slice(0).channels();
    const int rowStride = width * channels;

    // 1. Create a temporary result volume to avoid calculation contamination.
    // We do this by creating a vector of empty images and passing it to the Volume constructor.
    std::vector<Image> resultSlices;
    resultSlices.reserve(depth);
    for (int z = 0; z < depth; ++z) {
        resultSlices.emplace_back(width, height, channels);
    }
    Volume result(std::move(resultSlices));

    auto accumulateXColumn = [&](std::array<int, 256>& counts,
                                 int centerX,
                                 int centerY,
                                 int centerZ,
                                 int channel,
                                 int delta) {
        for (int kz = -offset; kz <= offset; ++kz) {
            const int clampedZ = std::clamp(centerZ + kz, 0, depth - 1);
            const unsigned char* srcSlice = volume.slice(clampedZ).data();

            for (int ky = -offset; ky <= offset; ++ky) {
                const int clampedY = std::clamp(centerY + ky, 0, height - 1);
                const int rowBase = clampedY * rowStride;
                const int clampedX = std::clamp(centerX, 0, width - 1);
                const int srcIndex = rowBase + clampedX * channels + channel;
                counts[srcSlice[srcIndex]] += delta;
            }
        }
    };

    auto buildHistogramAt = [&](std::array<int, 256>& counts,
                                int centerY,
                                int centerZ,
                                int channel) {
        counts.fill(0);
        for (int dx = -offset; dx <= offset; ++dx) {
            accumulateXColumn(counts, dx, centerY, centerZ, channel, 1);
        }
    };

    // 2. Loop through every voxel in the 3D space
    for (int z = 0; z < depth; ++z) {
        unsigned char* dstSlice = result.slice(z).data();
        for (int y = 0; y < height; ++y) {
            for (int c = 0; c < channels; ++c) {
                // Build the first voxel histogram in the row once, then slide it
                // across x by removing the outgoing column and adding the new one.
                std::array<int, 256> counts = {};
                buildHistogramAt(counts, y, z, c);

                for (int x = 0; x < width; ++x) {
                    const int pixelBase = (y * width + x) * channels;
                    dstSlice[pixelBase + c] =
                        HistogramMedian::findMedianFromHistogram(counts, numElements);

                    if (x + 1 < width) {
                        accumulateXColumn(counts, x - offset, y, z, c, -1);
                        accumulateXColumn(counts, x + offset + 1, y, z, c, 1);
                    }
                }
            }
        }
    }

    // 5. Move the processed data back into the original volume
    volume = std::move(result);
}
