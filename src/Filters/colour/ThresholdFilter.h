#pragma once

#include <string>
#include "Filters/Filter.h"

class Image; 

class Threshold : public Filter {
private:
    int threshold_value; 

public:
    // Constructor declaration
    explicit Threshold(int value);

    // Overridden function declarations
    std::string name() const override;
    void apply(Image& image) override;
};