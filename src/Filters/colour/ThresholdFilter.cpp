#include "ThresholdFilter.h"
#include "Image/Image.h"
#include <algorithm>

// Constructor implementation
Threshold::Threshold(int value, ThresholdType type) 
    : threshold_value(value), type(type) {}

// name() implementation
std::string Threshold::name() const {
    std::string type_str = (type == ThresholdType::HSV) ? "HSV" : "HSL";
    return "Threshold Filter (Value: " + std::to_string(threshold_value) + ", Type: " + type_str + ")";
}

// apply() implementation
void Threshold::apply(Image& image) {
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            
            // Greyscale input
            if (image.channels() == 1) {
                unsigned char val = image.at(x, y, 0);
                image.at(x, y, 0) = (val > threshold_value) ? 255 : 0;
            } 
            // RGB input
            else if (image.channels() >= 3) {
                unsigned char r = image.at(x, y, 0);
                unsigned char g = image.at(x, y, 1);
                unsigned char b = image.at(x, y, 2);

                unsigned char max_val = std::max({r, g, b});
                unsigned char min_val = std::min({r, g, b});

                int intensity = 0;
                if (type == ThresholdType::HSV) {
                    intensity = max_val; // HSV Value is just the max of RGB
                } else {
                    intensity = (max_val + min_val) / 2; // HSL Lightness
                }

                // Determine if the pixel passes the threshold
                unsigned char out_val = (intensity > threshold_value) ? 255 : 0;
                
                image.at(x, y, 0) = out_val;
                image.at(x, y, 1) = out_val;
                image.at(x, y, 2) = out_val;
            }
        }
    }
}