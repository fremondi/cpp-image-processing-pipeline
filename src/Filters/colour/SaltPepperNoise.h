#pragma once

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
    
    // Implemented inline
    std::string name() const override { return "SaltPepper"; }

private:
    float amount_;
};