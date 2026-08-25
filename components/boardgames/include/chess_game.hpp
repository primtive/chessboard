#pragma once

#include <thread>
#include "chess.hpp"
#include "board_game.hpp"
#include "engine.hpp"
#include "constants.hpp"
#include <random>

enum class PlayerType
{
    WHITE,
    BLACK
};

class ChessGame : public BoardGame
{
private:
    chess::Board game;
    BoardColor engineColor;
    std::unique_ptr<Engine> engine;
    const bool isEngineGame;
    Square checkSquare;

    void makeMove(Move move) override
    {
        if (move.typeOf() == Move::ENPASSANT) // Взятие на проходе
        {
            Rank rank = move.to().rank() == Rank::RANK_3 ? Rank::RANK_4 : Rank::RANK_5;
            Square enpassantSquare = Square(move.to().file(), rank);
            setIncorrectSquare(enpassantSquare);
        }
        if (move.typeOf() == Move::CASTLING) // Ракировка
        {
            BoardColor color = game.sideToMove();
            bool isKingSide = move.to().file() > game.kingSq(color).file();
            Square king_square = Square::castling_king_square(isKingSide, color);
            Square rook_square = Square::castling_rook_square(isKingSide, color);

            setIncorrectSquare(rook_square);
            selectedSquare = king_square;
            board.setCell(selectedSquare, Color::Purple);
        }
        game.makeMove(move);
        if (isEngineGame && game.sideToMove() == engineColor)
            engine->makeMove(move);
        chess::movegen::legalmoves(moves, game);
    }
    void updateAvailableMoves() override
    {
        chess::movegen::legalmoves(moves, game);
    }

    void handleEngineMove(Move move)
    {
        game.makeMove(move);
        chess::movegen::legalmoves(moves, game);
        setIncorrectSquare(move.from());
        setIncorrectSquare(move.to());
        board.display();
    }

    static int rand_range(int n)
    {
        return rand() % n;
    }
    std::string generate_chess960_fen()
    {
        // размещаем белые фигуры на 1-й линии согласно правилам Chess960
        // индексы 0..7 соответствуют файлам a..h
        std::vector<char> back(8, '.');

        // 1) два слона на клетках разных цветов
        std::vector<int> even = {0, 2, 4, 6};
        std::vector<int> odd = {1, 3, 5, 7};
        int b1 = even[rand_range((int)even.size())];
        int b2 = odd[rand_range((int)odd.size())];
        back[b1] = 'B';
        back[b2] = 'B';

        // 2) ферзь в любой пустой
        std::vector<int> empty;
        for (int i = 0; i < 8; ++i)
            if (back[i] == '.')
                empty.push_back(i);
        int q = empty[rand_range((int)empty.size())];
        back[q] = 'Q';

        // 3) два коня в двух случайных пустых
        empty.clear();
        for (int i = 0; i < 8; ++i)
            if (back[i] == '.')
                empty.push_back(i);
        std::shuffle(empty.begin(), empty.end(), std::mt19937{std::random_device{}()});
        int n1 = empty[0], n2 = empty[1];
        back[n1] = 'N';
        back[n2] = 'N';

        // 4) оставшиеся 3 клетки: должны быть R, K, R так, чтобы K между ладьями
        empty.clear();
        for (int i = 0; i < 8; ++i)
            if (back[i] == '.')
                empty.push_back(i);
        std::sort(empty.begin(), empty.end()); // e0 < e1 < e2
        int rL = empty[0], k = empty[1], rR = empty[2];
        back[rL] = 'R';
        back[k] = 'K';
        back[rR] = 'R';

        // --------- строим FEN ----------
        // 8-я линия: чёрные фигуры в том же порядке, но в нижнем регистре
        std::string rank8;
        rank8.reserve(8);
        for (int i = 0; i < 8; ++i)
            rank8.push_back(std::tolower(back[i]));

        // 1-я линия: белые фигуры
        std::string rank1(back.begin(), back.end());

        // поле рокировок по X-FEN (Shredder-FEN)
        auto castling_field = [&]()
        {
            const char files[] = "abcdefgh";
            // белые
            int rW_L = rL, rW_R = rR; // слева/справа от короля
            std::string c;
            // белая «королевская» рокировка (ладья справа от короля)
            if (rW_R == 7)
                c.push_back('K');
            else
                c.push_back(std::toupper(files[rW_R]));
            // белая «ферзёвая» рокировка (ладья слева от короля)
            if (rW_L == 0)
                c.push_back('Q');
            else
                c.push_back(std::toupper(files[rW_L]));

            // чёрные: индексы те же (симметрия), буквы строчные
            int rB_L = rL, rB_R = rR;
            if (rB_R == 7)
                c.push_back('k');
            else
                c.push_back(std::tolower(files[rB_R]));
            if (rB_L == 0)
                c.push_back('q');
            else
                c.push_back(std::tolower(files[rB_L]));
            return c;
        }();

        // собираем весь FEN
        // 8/7/6/5/4/3/2/1
        std::string fen;
        fen.reserve(64);
        fen = rank8;
        fen += "/pppppppp/8/8/8/8/PPPPPPPP/";
        fen += rank1;
        fen += " w ";          // ход белых в стартовой позиции
        fen += castling_field; // рокировки по X-FEN
        fen += " - 0 1";       // en passant, halfmove, fullmove

        return fen;
    }

public:
    ChessGame(Board &board,
              sensors_t &sensors, bool is960 = false)
        : BoardGame(board, sensors),
          //   game("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQK2R w KQkq - 0 1"),
          engineColor(BoardColor::NONE),
          isEngineGame(false)
    {
        if (is960)
            game = chess::Board(generate_chess960_fen(), true);
        else
            game = chess::Board(constants::STARTPOS);
    };
    ChessGame(Board &board,
              sensors_t &sensors,
              BoardColor engineColor,
              std::unique_ptr<Engine> engine,
              std::string fen)
        : BoardGame(board, sensors),
          game(fen),
          engineColor(engineColor),
          engine(std::move(engine)),
          isEngineGame(true) {};
    void start() override
    {
        isGameStarted = true;
        chess::movegen::legalmoves(moves, game);
        if (engineColor != BoardColor::NONE)
        {
            engine->setMoveHandler([this](const std::string &uci_move)
                                   { 
                                    Move move = chess::uci::uciToMove(game, uci_move);
                                    handleEngineMove(move); });
            std::thread t([this]
                          { engine->start(); });
            t.detach();
        }
    }
    void handle(uint8_t x, uint8_t y, bool state) override
    {
        if (!isGameStarted)
        {
            checkPosition();
            return;
        }

        Square square = Square(static_cast<File>(x), static_cast<Rank>(y));
        processPieceMove(square, state);

        chess::GameResult gameResult = game.isGameOver().second;
        if (gameResult != chess::GameResult::NONE)
        {
            Color whiteKingColor = Color::Orange;
            Color blackKingColor = Color::Orange;
            switch (gameResult)
            {
            case chess::GameResult::WIN:
                whiteKingColor = Color::Red;
                blackKingColor = Color::Green;
                break;
            case chess::GameResult::LOSE: // White wins
                whiteKingColor = Color::Green;
                blackKingColor = Color::Red;
                break;
            default:
                break;
            }
            board.setCell(game.kingSq(BoardColor::WHITE), whiteKingColor);
            board.setCell(game.kingSq(BoardColor::BLACK), blackKingColor);
            board.display();
            // controller_ptr->resetGame();
            return;
        }
        if (game.inCheck()) // Проверка на шах
        {
            checkSquare = game.kingSq(game.sideToMove()); // Сохраняем клетку короля, если он под шахом
            board.setCell(checkSquare, Color::Orange);
        }
        else if (checkSquare != Square::NO_SQ)
        {
            board.setCell(checkSquare);
            checkSquare = Square::NO_SQ; // Сбрасываем клетку шаха
        }

        std::string fen = game.getFen();
#ifdef PRINT_FEN
        printBoardFromFen(fen);
#endif
        board.display();
    }
    Piece getPieceAt(Square square) override
    {
        return game.at<Piece>(square);
    }
};