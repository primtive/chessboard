#pragma once
#include "move.hpp"
#include "color.hpp"

class Matrix;

class Board
{
    Matrix &matrix;
    static const uint8_t CELL_SIZE = 2;

public:
    Board(Matrix &matrix);
    void display();
    void init();

    void setCell(Square square); // Clear cell
    void setCell(Square square, Color color);
    void setCell(uint8_t x, uint8_t y); // Clear cell
    void setCell(uint8_t x, uint8_t y, Color color);
};