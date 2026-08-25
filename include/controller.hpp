#pragma once

#include "board_game.hpp"

#include "lichess.hpp"
#include "sensors.hpp"
#include "matrix.hpp"

class Controller
{

public:
    Sensors sensors;
    Matrix matrix;
    std::unique_ptr<BoardGame> game;

    Controller() : board(matrix) {}
    void init();
    void initChess();
    void initChess960();
    void initOfflineBot();
    void initLichess(lichess::Game game_);
    void initCheckers();
    void startGame();
    void resetGame();

private:
    Board board;
};