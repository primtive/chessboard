#include "matrix.hpp"
#include "square.hpp"
#include "board.hpp"

#define CELL_SIZE 2

Board::Board(Matrix &matrix) : matrix(matrix) {}

void Board::init()
{
    for (uint8_t x = 0; x < matrix.SIZE; ++x)
    {
        for (uint8_t y = 0; y < matrix.SIZE; ++y)
        {
            if ((x / 2 + y / 2) % 2 == 0)
            {
                matrix.setCellColor(x, y, Color::White);
            }
            else
            {
                matrix.setCellColor(x, y, Color::Black);
            }
        }
    }
    matrix.display();
}

void Board::display()
{
    matrix.display();
}

// void Board::initWithAnim()
// {
//     leds_t leds;
//     for (uint8_t x = 0; x < matrix.SIZE; ++x)
//     {
//         for (uint8_t y = 0; y < matrix.SIZE; ++y)
//         {
//             if ((x / 2 + y / 2) % 2 == 0)
//             {
//                 leds[y][x] = Color::White;
//             }
//         }
//     }
//     matrix.displayWithAnim(leds);
// }

void Board::setCell(Square square)
{
    setCell(static_cast<uint8_t>(square.file()), static_cast<uint8_t>(square.rank()));
}

void Board::setCell(Square square, Color color)
{
    setCell(static_cast<uint8_t>(square.file()), static_cast<uint8_t>(square.rank()), color);
}

void Board::setCell(u_int8_t x, u_int8_t y)
{
    const Color color = (x + y) % 2 == 0 ? Color::White : Color::Black;
    setCell(x, y, color);
}

void Board::setCell(u_int8_t x, u_int8_t y, Color color)
{
    for (uint8_t inX = 0; inX < CELL_SIZE; ++inX)
    {
        for (uint8_t inY = 0; inY < CELL_SIZE; ++inY)
        {
            matrix.setCellColor(x * CELL_SIZE + inX, y * CELL_SIZE + inY, color);
        }
    }
}