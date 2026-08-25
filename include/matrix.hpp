#pragma once

#include "color.hpp"
#include <Arduino.h>
#include <FastLED.h>

#define MATRIX_SIZE 16
#define MATRIX_GPIO 14


class Matrix
{
public:
    static constexpr uint8_t SIZE = MATRIX_SIZE;
    static constexpr float CENTER = SIZE / 2.0f;

    Matrix();
    void setCellColor(uint8_t x, uint8_t y, Color color);
    void fill(Color color);
    void clear();
    void display();
    void displayWithAnim() {}
    void setBrightness(uint8_t br) {
        FastLED.setBrightness((uint8_t)(br / 40.0f * 255.0f));
        FastLED.show();
    }

protected:
    CRGB leds_[MATRIX_SIZE * MATRIX_SIZE];

    int xyToIndex(int x, int y)
    {
        // Змейка: четная строка слева направо, нечетная справа налево
        if (y % 2 == 0)
        {
            return y * SIZE + x;
        }
        else
        {
            return y * SIZE + (SIZE - 1 - x);
        }
    }
};