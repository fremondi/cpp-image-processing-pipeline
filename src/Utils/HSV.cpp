#include "HSV.h"

#include <algorithm>
#include <cmath>

/**
 * @brief Convert RGB values to HSV colourspace.
 *
 * @param r, g, b Input RGB values in [0, 255]
 * @param h Output hue in [0, 360)
 * @param s Output saturation in [0.0, 1.0]
 * @param v Output value in [0.0, 1.0]
 */
void HSV::RGBtoHSV(unsigned char r,
                   unsigned char g,
                   unsigned char b,
                   float& h,
                   float& s,
                   float& v)
{
    float rf = r / 255.0f;
    float gf = g / 255.0f;
    float bf = b / 255.0f;

    float maxv = std::max({rf, gf, bf});
    float minv = std::min({rf, gf, bf});
    float diff = maxv - minv;

    v = maxv;

    if (maxv == 0)
        s = 0;
    else
        s = diff / maxv;

    if (diff == 0)
        h = 0;
    else if (maxv == rf)
        h = 60 * std::fmod(((gf - bf) / diff), 6);
    else if (maxv == gf)
        h = 60 * (((bf - rf) / diff) + 2);
    else
        h = 60 * (((rf - gf) / diff) + 4);

    if (h < 0)
        h += 360;
}


/**
 * @brief Convert HSV values back to RGB colourspace.
 *
 * @param h Input hue in [0, 360)
 * @param s Input saturation in [0.0, 1.0]
 * @param v Input value in [0.0, 1.0]
 * @param r, g, b Output RGB values in [0, 255]
 */
void HSV::HSVtoRGB(float h,
                   float s,
                   float v,
                   unsigned char& r,
                   unsigned char& g,
                   unsigned char& b)
{
    float c = v * s;
    float x = c * (1 - std::fabs(std::fmod(h / 60.0f, 2) - 1));
    float m = v - c;

    float rf = 0;
    float gf = 0;
    float bf = 0;

    if (h < 60)
    {
        rf = c; gf = x; bf = 0;
    }
    else if (h < 120)
    {
        rf = x; gf = c; bf = 0;
    }
    else if (h < 180)
    {
        rf = 0; gf = c; bf = x;
    }
    else if (h < 240)
    {
        rf = 0; gf = x; bf = c;
    }
    else if (h < 300)
    {
        rf = x; gf = 0; bf = c;
    }
    else
    {
        rf = c; gf = 0; bf = x;
    }

    r = static_cast<unsigned char>((rf + m) * 255);
    g = static_cast<unsigned char>((gf + m) * 255);
    b = static_cast<unsigned char>((bf + m) * 255);
}