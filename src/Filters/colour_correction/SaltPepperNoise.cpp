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
    if (image.empty() || amount <= 0.0f) {
        return;
    }

    std::uniform_real_distribution<float> dist(0.0f, 100.0f);
    unsigned char* pixels = image.data();
    const int channels = image.channels();
    const int colorChannels = (channels >= 3) ? 3 : 1;
    const int totalPixels = image.width() * image.height();
    const float saltThreshold = amount * 0.5f;

    // Keep the preserved row-major traversal and random decision order
    // unchanged so seeded benchmark comparisons stay byte-for-byte identical.
    unsigned char* pixel = pixels;
    for (int pixelIndex = 0; pixelIndex < totalPixels; ++pixelIndex, pixel += channels) {
        float rand_val = dist(gen);

        if (rand_val < amount) {
            const unsigned char noise_val = (rand_val < saltThreshold) ? 0 : 255;

            if (colorChannels == 1) {
                pixel[0] = noise_val;
            } else {
                pixel[0] = noise_val;
                pixel[1] = noise_val;
                pixel[2] = noise_val;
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
