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

SaltPepperFilter::SaltPepperFilter(float amount) : amount_(amount) {}

void SaltPepperFilter::apply(Image& image) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);

    // Iterate through all pixels, and fill noise according to percent chance
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            float rand_val = dist(gen);

            if (rand_val < amount_) {
                // Coinflip to fill white or black
                unsigned char noise_val = (rand_val < (amount_ / 2.0f)) ? 0 : 255;

                // Apply to channel(s) as appropriate
                int color_channels = (image.channels() >= 3) ? 3 : 1;
                
                for (int c = 0; c < color_channels; ++c) {
                    image.at(x, y, c) = noise_val;
                }
            }
        }
    }
}