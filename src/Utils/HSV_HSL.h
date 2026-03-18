#ifndef HSV_HSL_H
#define HSV_HSL_H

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