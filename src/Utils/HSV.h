#ifndef HSV_H
#define HSV_H

/**
 * @brief Utility class for RGB ↔ HSV colourspace conversion.
 */
class HSV
{
public:

    /**
     * @brief Convert RGB to HSV.
     */
    static void RGBtoHSV(unsigned char r,
                         unsigned char g,
                         unsigned char b,
                         float& h,
                         float& s,
                         float& v);

    /**
     * @brief Convert HSV to RGB.
     */
    static void HSVtoRGB(float h,
                         float s,
                         float v,
                         unsigned char& r,
                         unsigned char& g,
                         unsigned char& b);

};

#endif