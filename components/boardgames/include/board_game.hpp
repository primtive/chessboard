#pragma once
#include "move.hpp"
#include "square.hpp"
#include "board.hpp"
#include <vector>
#include <algorithm>
#include "color.hpp"
#include "sensors_handler.hpp"
#include "piece.hpp"

// #define PRINT_FEN

class BoardGame : public ISensorsHandler
{
protected:
    Board &board;
    sensors_t &sensors;
    std::vector<Square> incorrect_squares{};
    Square felledSquare;
    Square selectedSquare;
    Square selectedAttackedSquare;
    Square selected_square;
    Movelist moves;
    bool isGameStarted = false;

#ifdef PRINT_FEN
    static void printBoardFromFen(const std::string &fen)
    {
        std::vector<std::vector<char>> board(8, std::vector<char>(8, ' '));

        size_t fenIndex = 0;
        int row = 0;
        int col = 0;

        // Парсим часть FEN, описывающую расположение фигур
        while (fenIndex < fen.size() && fen[fenIndex] != ' ')
        {
            char c = fen[fenIndex];

            if (c == '/')
            {
                // Новая строка доски
                row++;
                col = 0;
            }
            else if (isdigit(c))
            {
                // Пустые клетки
                int empty = c - '0';
                for (int i = 0; i < empty; i++)
                {
                    if (col < 8)
                    {
                        board[row][col] = '.';
                        col++;
                    }
                }
            }
            else
            {
                // Фигура
                if (col < 8)
                {
                    board[row][col] = c;
                    col++;
                }
            }

            fenIndex++;
        }

        // Выводим доску
        std::cout << "  +-----------------+" << std::endl;
        for (int i = 0; i < 8; i++)
        {
            std::cout << 8 - i << " | ";
            for (int j = 0; j < 8; j++)
            {
                std::cout << board[i][j] << " ";
            }
            std::cout << "|" << std::endl;
        }
        std::cout << "  +-----------------+" << std::endl;
        std::cout << "    a b c d e f g h" << std::endl;
    }
#endif
    void setIncorrectSquare(const Square square)
    {
        board.setCell(square, Color::Red);
        incorrect_squares.push_back(square);
    }
    void clearPossibleMoves()
    {
        board.init();
        for (const auto &sq : incorrect_squares)
        {
            board.setCell(sq, Color::Red);
        }
    }
    void highlightPossibleMoves(Square square)
    {
        for (const auto &move : moves)
        {
            if (move.from() == square)
            {
                board.setCell(move.to(), Color::Blue);
            }
        }
        board.setCell(square, Color::Purple); // Выделяем выбранную фигуру
    }
    void processPieceMove(Square square, bool state)
    {

        auto incorrectSquareIt = std::find(incorrect_squares.begin(),
                                           incorrect_squares.end(),
                                           square);
        if (incorrectSquareIt != incorrect_squares.end())
        {
            board.setCell(*incorrectSquareIt);
            incorrect_squares.erase(incorrectSquareIt);
            return;
        }

        if (state)
        {
            if (selectedSquare == Square::NO_SQ && selectedAttackedSquare == Square::NO_SQ) // Поставили фигуру когда нет выбранной
            {
                setIncorrectSquare(square);
            }
            else if (selectedAttackedSquare == square) // Вернули на место атакованную фигуру
            {
                selectedAttackedSquare = Square::NO_SQ;
                board.setCell(square);
                for (const auto &move : moves)
                {
                    if (move.to() == square)
                    {
                        board.setCell(move.from());
                    }
                }
            }
            else if (square == selectedSquare) // Снятие выделения с выбранной фигуры, поставленной на место
            {
                clearPossibleMoves();
                selectedSquare = Square::NO_SQ;
            }
            else
            {
                for (const auto &move : moves)
                {
                    if (move.from() == selectedSquare && move.to() == square) // Сделан ход
                    {
                        if (felledSquare != Square::NO_SQ && felledSquare != move.to())
                        {
                            break;
                        }
                        if (felledSquare != Square::NO_SQ)
                            felledSquare = Square::NO_SQ; // Сбрасываем срубленную фигуру
                        clearPossibleMoves();

                        makeMove(move);
                        selectedSquare = Square::NO_SQ;
                        return;
                    }
                }
                setIncorrectSquare(square); // Если не нашли ход, то выделяем неправильный ход
            }
        }
        else
        {
            if (selectedSquare != Square::NO_SQ || selectedAttackedSquare != Square::NO_SQ) // Если фигура уже выбрана
            {
                for (const auto &move : moves)
                {
                    if (square == move.to() && move.from() == selectedSquare) // Убираем фигуру с доски, когда рубим
                    {
                        clearPossibleMoves();
                        if (move.typeOf() == Move::CASTLING) // Ракировка
                        {
                            makeMove(move);
                        }
                        else
                        {
                            felledSquare = move.to();
                            board.setCell(felledSquare, Color::Purple);
                        }
                        return;
                    }
                    else if (square == move.from() && move.to() == selectedAttackedSquare) // Убираем нашу фигуру с доски, когда рубим
                    {
                        // board.setCell(square);
                        for (const auto &move : moves)
                        {
                            if (move.to() == selectedAttackedSquare)
                            {
                                board.setCell(move.from());
                            }
                        }
                        felledSquare = move.to();
                        board.setCell(felledSquare, Color::Purple);
                        selectedSquare = square;
                        selectedAttackedSquare = Square::NO_SQ;
                        return;
                    }
                }
                setIncorrectSquare(square); // Выделение неправильного хода, если фигура уже выбрана
            }
            else
            {
                for (const auto &move : moves)
                {
                    if (square == move.from()) // Выбор фигуры и выделение возможных ходов
                    {
                        selectedSquare = square;
                        highlightPossibleMoves(square);
                        return;
                    }
                    else if (square == move.to()) // Если сначала убираем срубленную фигуру
                    {
                        selectedAttackedSquare = square;
                        board.setCell(square, Color::Blue);
                        for (const auto &move : moves)
                        {
                            if (move.to() == square)
                            {
                                board.setCell(move.from(), Color::Purple);
                            }
                        }
                        return;
                    }
                }
                // Выделение фигуры, которой нельзя ходить
                setIncorrectSquare(square);
            }
        }
    }

public:
    BoardGame(Board &board, sensors_t &sensors) : board(board), sensors(sensors) {};
    virtual ~BoardGame()
    {
        board.init();
    };
    void highlightPieces()
    {
        for (uint8_t x = 0; x < BOARD_SIZE; ++x)
        {
            for (uint8_t y = 0; y < BOARD_SIZE; ++y)
            {
                Square square = Square(static_cast<File>(x), static_cast<Rank>(y));
                Piece piece = getPieceAt(square);
                Color color = Color::Black;
                switch (piece.type())
                {
                case static_cast<std::uint8_t>(PieceType::PAWN):
                    color = Color::Purple;
                    break;
                case static_cast<std::uint8_t>(PieceType::KNIGHT):
                    color = Color::Red;
                    break;
                case static_cast<std::uint8_t>(PieceType::BISHOP):
                    color = Color::Green;
                    break;
                case static_cast<std::uint8_t>(PieceType::ROOK):
                    color = Color::Orange;
                    break;
                case static_cast<std::uint8_t>(PieceType::QUEEN):
                    color = Color::Blue;
                    break;
                case static_cast<std::uint8_t>(PieceType::KING):
                    color = Color::White;
                    break;
                }
                board.setCell(square, color);
            }
        }
        board.display();
    }
    bool checkPosition()
    {
        board.init();
        bool isOk = true;
        for (uint8_t x = 0; x < BOARD_SIZE; ++x)
        {
            for (uint8_t y = 0; y < BOARD_SIZE; ++y)
            {
                Square square = Square(static_cast<File>(x), static_cast<Rank>(y));
                PieceType pieceType = getPieceAt(square).type();

                if (sensors[y][x] != (pieceType != PieceType::NONE))
                {
                    board.setCell(x, y, sensors[y][x] ? Color::Red : Color::Green);
                    isOk = false;
                }
            }
        }
        board.display();
        return isOk;
    };
    bool getGameStarted() const { return isGameStarted; }
    virtual Piece getPieceAt(Square square) = 0;
    virtual void updateAvailableMoves() = 0;
    virtual void makeMove(Move move) = 0;
    virtual void start() = 0;
};
