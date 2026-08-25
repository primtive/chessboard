#pragma once

#include <cstdint>
#include <cmath>

struct Color
{
public:
    uint8_t r, g, b;
    Color() : r(0), g(0), b(0) {}
    Color(uint8_t r, uint8_t g, uint8_t b) : r(r), g(g), b(b) {}

    bool operator==(Color a) const
    {
        if (a.r == r && a.g == g && a.b == b)
            return true;
        else
            return false;
    }

    Color operator*(uint8_t brightness) const
    {
        if (brightness == 0)
            return Color(0, 0, 0);
        if (brightness > 10)
            brightness = 10;

        float x = brightness / 10.0f;
        float scale = pow(x, 1.5f); // slow

        return Color(
            static_cast<uint8_t>(r * scale),
            static_cast<uint8_t>(g * scale),
            static_cast<uint8_t>(b * scale));
    }

    static const Color White;
    static const Color Black;
    static const Color Red;
    static const Color Green;
    static const Color Blue;
    static const Color Orange;
    static const Color Purple;
};

inline const Color Color::White(255, 255, 255);
inline const Color Color::Black(0, 0, 0);
inline const Color Color::Red(255, 0, 0);
inline const Color Color::Green(0, 255, 0); // Green color for highlighting
inline const Color Color::Blue(0, 0, 255);  // Blue color for highlighting
inline const Color Color::Orange(255, 165, 0);
inline const Color Color::Purple(171, 5, 171); // Purple color for highlighting