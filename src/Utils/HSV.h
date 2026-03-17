#ifndef HSV_H
#define HSV_H

class HSV
{
public:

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

};

#endif