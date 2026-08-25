#include "chess_game.hpp"
#include "checkers_game.hpp"
// #include "engine_lichess.hpp"
#include "engine_random.hpp"
#include "lichess.hpp"
#include "sensors.hpp"
#include "matrix.hpp"

#include "controller.hpp"

void Controller::init()
{
    // board.initWithAnim();
    board.init();
}
void Controller::initChess()
{
    game = std::make_unique<ChessGame>(board,
                                       sensors.state);
    if (game->checkPosition())
        startGame();
}
void Controller::initChess960()
{
    game = std::make_unique<ChessGame>(board,
                                       sensors.state, true);
    if (game->checkPosition())
        startGame();
}
void Controller::initCheckers()
{
    game = std::make_unique<CheckersGame>(board,
                                          sensors.state);
    if (game->checkPosition())
        startGame();
}
void Controller::initOfflineBot()
{
    BoardColor engineColor = BoardColor::WHITE;
    std::string fen = constants::STARTPOS;
    std::unique_ptr<Engine> engine = std::make_unique<EngineRandom>(engineColor, fen);
    game = std::make_unique<ChessGame>(board,
                                       sensors.state,
                                       engineColor,
                                       std::move(engine),
                                       fen);
    if (game->checkPosition())
        startGame();
}
void Controller::initLichess(lichess::Game game_)
{
    // chess::Color engineColor = game_.isEngineWhite ? chess::Color::WHITE : chess::Color::BLACK;
    // std::unique_ptr<Engine> engine = std::make_unique<EngineLichess>(game_.id, engineColor);
    // game = std::make_unique<ChessGame>(chessboard,
    //                                    sensors.state,
    //                                    engineColor,
    //                                    std::move(engine),
    //                                    game_.fen);
    // if (game->checkPosition())
    //     startChess();
}
void Controller::startGame()
{
    game->start();
    sensors.setHandler(game.get());
}
void Controller::resetGame()
{
    game.reset();
    sensors.setHandler(nullptr);
    is_game_active = false;
}