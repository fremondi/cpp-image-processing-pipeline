#include "MinIPProjection.h"

Image MinIPProjection::apply(const Volume& volume) const {
    const auto [start, end] = slabBounds(volume);

    Image output(volume.width(), volume.height(), volume.slice(start).channels());

    for (int y = 0; y < volume.height(); ++y) {
        for (int x = 0; x < volume.width(); ++x) {
            for (int c = 0; c < output.channels(); ++c) {
                // Seed from the first slice so single-slice slabs work without sentinels.
                unsigned char best = volume.at(x, y, start, c);

                for (int z = start + 1; z <= end; ++z) {
                    const unsigned char value = volume.at(x, y, z, c);
                    if (value < best) {
                        best = value;
                    }
                }

                output.at(x, y, c) = best;
            }
        }
    }

    return output;
}
