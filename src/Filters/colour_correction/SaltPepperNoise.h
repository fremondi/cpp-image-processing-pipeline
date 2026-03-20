// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include <cstdint>
#include <string>
#include "Filters/Filter.h"

// Forward declaration since we only use Image by reference
class Image;

/**
 * @brief Adds salt-and-pepper noise to the image.
 * @param amount Noise density as a percentage in [0, 100].
 */
class SaltPepperFilter : public Filter {
public:
    explicit SaltPepperFilter(float amount);

    void apply(Image& image) override;
    void applyWithSeed(Image& image, std::uint32_t seed);
    
    // Implemented inline
    std::string name() const override { return "SaltPepper"; }

private:
    float amount_;
};
