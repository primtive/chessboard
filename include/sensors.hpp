#pragma once
#include "sensors_handler.hpp"

class Sensors
{
public:
    sensors_t state;
    uint8_t size;

    Sensors() : state(sensors_t(
                    BOARD_SIZE,
                    std::vector<bool>(BOARD_SIZE)))
    {
        // CHESS
        // for (int y = 0; y < size; ++y)
        // {
        //     for (int x = 0; x < size; ++x)
        //     {
        //         if (y < 2 || y > 5)
        //         {
        //             state[y][x] = true; // Изначально датчики в этих строках включены
        //         }
        //         else
        //         {
        //             state[y][x] = false; // Изначально датчики в этих строках выключены
        //         }
        //     }
        // }

        // CHECKERS
        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                // add white pieces to the top (in a checkerboard pattern of black spaces - not on white spaces)
                if ((y < 3 && (x % 2 == y % 2)) || (y >= BOARD_SIZE - 3 && (x % 2 == y % 2)))
                {
                    state[y][x] = true;
                }
            }
        }
    }
    void setHandler(ISensorsHandler *handler) { m_handler = handler; }
    void triggerSensor(uint8_t x, uint8_t y, bool mode)
    {
        state[y][x] = mode;
        if (m_handler)
        {
            m_handler->handle(x, y, mode);
        }
    }

private:
    ISensorsHandler *m_handler = nullptr;
};