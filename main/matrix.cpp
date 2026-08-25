#include "matrix.hpp"
#include "globals.hpp"
#include "esp_err.h"

#include <Arduino.h>
#include <FastLED.h>

Matrix::Matrix()
{
    FastLED.addLeds<WS2812B, MATRIX_GPIO>(leds_, MATRIX_SIZE * MATRIX_SIZE);
    setBrightness(brightness);

    clear();
    display();
}
void Matrix::setCellColor(uint8_t x, uint8_t y, Color color)
{
    if (x >= SIZE || y >= SIZE)
        return;

    leds_[xyToIndex(x, y)] = CRGB(color.r, color.g, color.b);
}
void Matrix::fill(Color color)
{
    for (int y = 0; y < SIZE; ++y)
    {
        for (int x = 0; x < SIZE; ++x)
        {
            leds_[xyToIndex(x, y)] = CRGB(color.r, color.g, color.b);
        }
    }
}
void Matrix::clear()
{
    fill(Color::Black);
}
void Matrix::display()
{
    FastLED.show();
}