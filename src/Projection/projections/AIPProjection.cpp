#include "AIPProjection.h"

#include <cstdint>

Image AIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);
    const std::uint64_t sampleCount = static_cast<std::uint64_t>(end - start + 1);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());

    for (int y = 0; y < volume.height(); ++y) {
        for (int x = 0; x < volume.width(); ++x) {
            for (int c = 0; c < output.channels(); ++c) {
                // Use a wide accumulator so deep slabs cannot overflow while averaging.
                std::uint64_t sum = 0;

                for (int z = start; z <= end; ++z) {
                    sum += volume.at(x, y, z, c);
                }

                // Integer division intentionally truncates toward zero for byte output.
                output.at(x, y, c) = static_cast<unsigned char>(sum / sampleCount);
            }
        }
    }

    return output;
}
