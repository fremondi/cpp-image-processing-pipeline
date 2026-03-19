// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Filters/Filter.h"
#include "Filters/colour_correction/ThresholdFilter.h"
#include "Image/Image.h"
#include <algorithm>

// Constructor implementation
ThresholdFilter::ThresholdFilter(int threshold, const std::string& colourspace) 
    : threshold_(threshold), colourspace_(colourspace) {}

// apply() implementation
void ThresholdFilter::apply(Image& image) {
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            
            // Greyscale input
            if (image.channels() == 1) {
                unsigned char val = image.at(x, y, 0);
                image.at(x, y, 0) = (val > threshold_) ? 255 : 0;
            } 
            // RGB input
            else if (image.channels() >= 3) {
                unsigned char r = image.at(x, y, 0);
                unsigned char g = image.at(x, y, 1);
                unsigned char b = image.at(x, y, 2);

                unsigned char max_val = std::max({r, g, b});
                unsigned char min_val = std::min({r, g, b});

                int intensity = 0;
                if (colourspace_ == "HSV") {
                    intensity = max_val; // HSV Value is just the max of RGB
                } else {
                    intensity = (max_val + min_val) / 2; // HSL Lightness
                }

                // Determine if the pixel passes the threshold
                unsigned char out_val = (intensity > threshold_) ? 255 : 0;
                
                image.at(x, y, 0) = out_val;
                image.at(x, y, 1) = out_val;
                image.at(x, y, 2) = out_val;
            }
        }
    }
}