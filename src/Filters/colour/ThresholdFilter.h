#pragma once

#include <string>
#include "Filters/Filter.h"

class Image; 

enum class ThresholdType {
    HSV,
    HSL
};

class Threshold : public Filter {
private:
    int threshold_value; 
    ThresholdType type;

public:
    explicit Threshold(int value, ThresholdType type = ThresholdType::HSV);

    std::string name() const override;
    void apply(Image& image) override;
};