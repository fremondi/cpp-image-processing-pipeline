// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#ifndef HSV_HSL_H
#define HSV_HSL_H

/**
 * @brief A utility class for color space conversions.
 *
 * This class provides static methods to convert pixel data between the standard 
 * RGB color space and the HSV (Hue, Saturation, Value) or HSL (Hue, Saturation, 
 * Lightness) color spaces. These conversions are essential for filters that 
 * need to manipulate color intensity or hue independently of one another 
 * (such as Histogram Equalisation or Emboss mapping).
 */
class HSV
{
public:

    // --- HSV ---
    static void RGBtoHSV(unsigned char r,
                         unsigned char g,
                         unsigned char b,
                         float& h,
                         float& s,
                         float& v);

    static void HSVtoRGB(float h,
                         float s,
                         float v,
                         unsigned char& r,
                         unsigned char& g,
                         unsigned char& b);

    // --- HSL ---
    static void RGBtoHSL(unsigned char r,
                         unsigned char g,
                         unsigned char b,
                         float& h,
                         float& s,
                         float& l);

    static void HSLtoRGB(float h,
                         float s,
                         float l,
                         unsigned char& r,
                         unsigned char& g,
                         unsigned char& b);
};

#endif