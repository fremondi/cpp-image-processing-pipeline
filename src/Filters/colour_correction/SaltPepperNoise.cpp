// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/Filter.h"
#include "Filters/colour_correction/SaltPepperNoise.h"
#include "Image/Image.h"
#include <random>

namespace {

template <typename Generator>
void applySaltPepperNoise(Image& image, float amount, Generator& gen)
{
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    // Keep the preserved traversal and random decision order unchanged so
    // benchmark and regression comparisons can match the original behaviour.
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            float rand_val = dist(gen);

            if (rand_val < amount) {
                unsigned char noise_val = (rand_val < (amount / 2.0f)) ? 0 : 255;
                int color_channels = (image.channels() >= 3) ? 3 : 1;

                for (int c = 0; c < color_channels; ++c) {
                    image.at(x, y, c) = noise_val;
                }
            }
        }
    }
}

} // namespace

SaltPepperFilter::SaltPepperFilter(float amount) : amount_(amount) {}

void SaltPepperFilter::apply(Image& image) {
    std::random_device rd;
    std::mt19937 gen(rd());
    applySaltPepperNoise(image, amount_, gen);
}

void SaltPepperFilter::applyWithSeed(Image& image, std::uint32_t seed) {
    std::mt19937 gen(seed);
    applySaltPepperNoise(image, amount_, gen);
}
