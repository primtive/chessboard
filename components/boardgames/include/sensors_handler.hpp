#pragma once
#include <cstdint>
#include <vector>

#define BOARD_SIZE 8
using sensors_t = std::vector<std::vector<bool>>;

class ISensorsHandler
{
public:
    virtual void handle(uint8_t x, uint8_t y, bool state) = 0;
    virtual ~ISensorsHandler() = default;
};