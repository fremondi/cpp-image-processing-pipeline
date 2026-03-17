#pragma once

#include "Filters/Filter.h"

/*
    Brightness filter declaration.

    This filter can either:
    - apply a fixed offset in the range -255 to 255 to every pixel channel
    - compute an automatic offset that shifts the global average intensity
      across the image to 128
*/

class BrightnessFilter : public Filter {
public:
    /*
        Construct the filter in manual mode using a fixed brightness offset.
    */
    explicit BrightnessFilter(int offset);

    /*
        Construct the filter in automatic mode.
    */
    BrightnessFilter();

    /*
        Apply the configured brightness adjustment in-place.
    */
    void apply(Image& image) override;

    /*
        Return a human-readable filter name.
    */
    std::string name() const override { return "Brightness"; }

private:
    int offset_ = 0;
    bool autoMode_ = false;
};
