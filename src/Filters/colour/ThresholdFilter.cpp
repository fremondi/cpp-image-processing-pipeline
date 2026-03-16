#include "ThresholdFilter.h"
#include "Image/Image.h"

// Constructor
Threshold::Threshold(int value) : threshold_value(value) {}

std::string Threshold::name() const {
    return "Threshold Filter (Value: " + std::to_string(threshold_value) + ")";
}

void Threshold::apply(Image& image) {
    // Loop over all pixels and apply the thresholding logic
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            for (int c = 0; c < image.channels(); ++c) {
                unsigned char current_pixel = image.at(x, y, c);
                
                if (current_pixel > threshold_value) {
                    image.at(x, y, c) = 255; // Set white
                } else {
                    image.at(x, y, c) = 0;   // Set black
                }
            }
        }
    }
}