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

    // 2. Loop through every voxel in the 3D space
    for (int z = 0; z < depth; ++z) {
        unsigned char* dstSlice = result.slice(z).data();
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const int pixelBase = (y * width + x) * channels;
                for (int c = 0; c < channels; ++c) {
                    // Build the histogram directly so we do not materialize the
                    // full neighborhood and then scan it a second time.
                    std::array<int, 256> counts = {};

                    // 3. Collect all voxel intensities within the kSize * kSize * kSize neighborhood
                    for (int kz = -offset; kz <= offset; ++kz) {
                        // Clamp z to the top/bottom slices of the volume
                        int clamped_z = std::clamp(z + kz, 0, depth - 1);
                        const unsigned char* srcSlice = volume.slice(clamped_z).data();
                        
                        for (int ky = -offset; ky <= offset; ++ky) {
                            // Clamp y to the top/bottom edges of the image
                            int clamped_y = std::clamp(y + ky, 0, height - 1);
                            const int rowBase = clamped_y * rowStride;
                            
                            for (int kx = -offset; kx <= offset; ++kx) {
                                // Clamp x to the left/right edges of the image
                                int clamped_x = std::clamp(x + kx, 0, width - 1);
                                const int srcIndex = rowBase + clamped_x * channels + c;
                                ++counts[srcSlice[srcIndex]];
                            }
                        }
                    }

                    // 4. HistogramMedian is optimized for the 8-bit voxel data used here.
                    unsigned char medianValue =
                        HistogramMedian::findMedianFromHistogram(counts, numElements);
                    
                    dstSlice[pixelBase + c] = medianValue;
                }
            }
        }
    }

    // 5. Move the processed data back into the original volume
    volume = std::move(result);
}
