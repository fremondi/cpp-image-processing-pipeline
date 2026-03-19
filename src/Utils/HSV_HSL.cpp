// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Utils/HSV_HSL.h"

#include <algorithm>
#include <cmath>

// =======================
// HSV
// =======================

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

    s = (maxv == 0.0f) ? 0.0f : diff / maxv;

    if (diff == 0.0f)
        h = 0.0f;
    else if (maxv == rf)
        h = 60.0f * std::fmod(((gf - bf) / diff), 6.0f);
    else if (maxv == gf)
        h = 60.0f * (((bf - rf) / diff) + 2.0f);
    else
        h = 60.0f * (((rf - gf) / diff) + 4.0f);

    if (h < 0.0f)
        h += 360.0f;
}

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

    float rf = 0, gf = 0, bf = 0;

    if (h < 60)       { rf = c; gf = x; bf = 0; }
    else if (h < 120) { rf = x; gf = c; bf = 0; }
    else if (h < 180) { rf = 0; gf = c; bf = x; }
    else if (h < 240) { rf = 0; gf = x; bf = c; }
    else if (h < 300) { rf = x; gf = 0; bf = c; }
    else              { rf = c; gf = 0; bf = x; }

    r = static_cast<unsigned char>((rf + m) * 255);
    g = static_cast<unsigned char>((gf + m) * 255);
    b = static_cast<unsigned char>((bf + m) * 255);
}

// =======================
// HSL
// =======================

void HSV::RGBtoHSL(unsigned char r,
                   unsigned char g,
                   unsigned char b,
                   float& h,
                   float& s,
                   float& l)
{
    float rf = r / 255.0f;
    float gf = g / 255.0f;
    float bf = b / 255.0f;

    float maxv = std::max({rf, gf, bf});
    float minv = std::min({rf, gf, bf});
    float diff = maxv - minv;

    l = (maxv + minv) / 2.0f;

    if (diff == 0.0f) {
        h = 0.0f;
        s = 0.0f;
        return;
    }

    float denom = 1.0f - std::fabs(2.0f * l - 1.0f);
    s = (denom == 0.0f) ? 0.0f : diff / denom;

    if (maxv == rf)
        h = 60.0f * std::fmod(((gf - bf) / diff), 6.0f);
    else if (maxv == gf)
        h = 60.0f * (((bf - rf) / diff) + 2.0f);
    else
        h = 60.0f * (((rf - gf) / diff) + 4.0f);

    if (h < 0.0f)
        h += 360.0f;
}

void HSV::HSLtoRGB(float h,
                   float s,
                   float l,
                   unsigned char& r,
                   unsigned char& g,
                   unsigned char& b)
{
    float c = (1.0f - std::fabs(2.0f * l - 1.0f)) * s;
    float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    float m = l - c / 2.0f;

    float rf = 0, gf = 0, bf = 0;

    if (h < 60)       { rf = c; gf = x; bf = 0; }
    else if (h < 120) { rf = x; gf = c; bf = 0; }
    else if (h < 180) { rf = 0; gf = c; bf = x; }
    else if (h < 240) { rf = 0; gf = x; bf = c; }
    else if (h < 300) { rf = x; gf = 0; bf = c; }
    else              { rf = c; gf = 0; bf = x; }

    r = static_cast<unsigned char>((rf + m) * 255);
    g = static_cast<unsigned char>((gf + m) * 255);
    b = static_cast<unsigned char>((bf + m) * 255);
}