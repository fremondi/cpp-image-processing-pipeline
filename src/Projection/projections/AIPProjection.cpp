#include "AIPProjection.h"

Image AIPProjection::apply(const Volume& volume) const {
    const int start = zStart(volume);
    const int end = zEnd(volume);
    const int count = end - start + 1;

    Image output(volume.width(), volume.height(), volume.slice(start).channels());

    for (int y = 0; y < volume.height(); ++y) {
        for (int x = 0; x < volume.width(); ++x) {
            for (int c = 0; c < output.channels(); ++c) {
                unsigned int sum = 0;

                for (int z = start; z <= end; ++z) {
                    sum += volume.at(x, y, z, c);
                }

                output.at(x, y, c) = static_cast<unsigned char>(sum / count);
            }
        }
    }

    return output;
}
