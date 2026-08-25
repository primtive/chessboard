#pragma once

#include <thread>
#include "board_game.hpp"
#include <print>
#include "engine.hpp"
#include <algorithm>

#define BOARD_SIZE 8

class CheckersBoard
{
public:
    /**
     * Responsible for generating a brand new board
     */
    CheckersBoard()
    {
        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                // add white pieces to the top (in a checkerboard pattern of black spaces - not on white spaces)
                if (y < 3 && isCheckerboardSpace(x, y))
                {
                    setPieceAt(x, y, Piece(PieceType::PAWN, BoardColor::WHITE));
                }
                // ... and black pieces to the bottom in the opposite pattern
                else if (y >= BOARD_SIZE - 3 && isCheckerboardSpace(x, y))
                {
                    setPieceAt(x, y, Piece(PieceType::PAWN, BoardColor::BLACK));
                }
                // AND ensure that all non-occupied spaces are null (we don't have
                // a default constructor for Pieces, so the normal initilizations are weird here)
                else
                {
                    setPieceAt(x, y, Piece::NONE);
                }
            }
        }
    };

    /**
     * Using the given move and piece, move the piece on the board and apply it to this board.
     * @param move The Move object to execute on the piece and board.
     * @param piece The Piece object that will be moved.
     */
    void applyMoveToBoard(const Move move)
    {
        Piece piece = getPieceAt(move.from().file(), move.from().rank());

        // find any pieces we've jumped in the process, and remove them as well
        std::vector<Square> felledSquares = move.felledSquares;
        for (const auto &square : felledSquares)
        {
            setPieceAt(square.file(),
                       square.rank(),
                       Piece::NONE);
        }

        // and, move this piece (WE PRESUME that it's this piece) from its old spot (both on board and with the piece itself)
        setPieceAt(move.from().file(), move.from().rank(), Piece::NONE);

        // do a favor to the piece and check if it should now be a king (it'll change itself)
        if (((piece.color() == BoardColor::WHITE) && static_cast<uint8_t>(move.to().rank()) == (BOARD_SIZE - 1)) ||
            ((piece.color() == BoardColor::BLACK) && static_cast<uint8_t>(move.to().rank()) == 0))
            piece = Piece(piece.color(), PieceType::QUEEN);

        // finally, set the move's destination to the piece we're moving
        setPieceAt(move.to().file(), move.to().rank(), piece);

        colorToMove = ~colorToMove;
    }

    /**
     * Get's the Piece object at this location. (doesn't error check)
     * @param x The x position of the Piece
     * @param y The y position of the Piece
     * @return The Piece here. (May be null)
     */
    Piece
    getPieceAt(File file, Rank rank) const
    {
        return boardArray[rank][file];
    }

    /**
     * @return Returns true if the given position on the board represents a "BLACK" square on the checkboard.
     * (The checkerboard in this case starts with a "white" space in the upper left hand corner
     * @param x The x location of the space
     * @param y The y location of the space
     */
    bool isCheckerboardSpace(File file, Rank rank) { return file % 2 == rank % 2; };

    std::vector<Move> getAvailablePieceMoves(Piece piece, Square sq)
    {
        std::vector<Move> moves;

        File file = sq.file();
        Rank rank = sq.rank();
        // change y endpoints based on kingness and color=direction of movement
        int startingY, yIncrement;
        if (colorToMove == BoardColor::WHITE)
        {
            // if it's white, we move from further down the board backwards to possible king position
            startingY = rank + 1;
            yIncrement = -2;
        }
        else
        {
            // if it's black, we move from further up the board forward to possible king position
            startingY = rank - 1;
            yIncrement = 2;
        }

        // use kingess to determine number of rows to check
        int rowsToCheck = 1; // default as non-king
        if (piece.type() == PieceType::QUEEN)
            rowsToCheck = 2;

        // iterate over the four spaces where normal (non-jumping) moves are possible
        for (int x = file - 1; x <= file + 1; x += 2)
        {
            // go over the rows (or row) (we iterate the number of times determined by the kingess above)
            int y = startingY - yIncrement; // add this so we can add the normal increment before the boundary checks
            for (int i = 0; i < rowsToCheck; i++)
            {
                // increment y if we need to (this will have no effect if we only run one iteration)
                y += yIncrement;

                // check for going off end of board, in which case just skip this iteration (we may do this twice if at a corner)
                if (isOverEdge(x, y))
                    continue;

                // add a move here if there's not a piece
                if (getPieceAt(x, y) == Piece::NONE)
                {
                    // this is not jump move in any case, and is always the first move
                    Move move = Move::make(Square(static_cast<File>(file), static_cast<Rank>(rank)),
                                           Square(static_cast<File>(x), static_cast<Rank>(y)),
                                           piece.type());
                    moves.push_back(move);
                }
            }
        }

        std::vector<Move> possibleJumps = getAvailablePieceJumps(piece, sq, sq, Move::NO_MOVE);
        moves.insert(moves.end(), possibleJumps.begin(), possibleJumps.end());
        moves.shrink_to_fit();
        return moves;
    }

    std::vector<Move> getAvailablePieceJumps(Piece piece, Square sq, Square origin, Move precedingMove)
    {
        // create expandable list of all moves
        std::vector<Move> moves;
        File file = sq.file();
        Rank rank = sq.rank();

        // this is the same as above except we're doing a large cube (4x4)
        // change y endpoints based on kingness and color=direction of movement
        int startingY, yIncrement;
        if (colorToMove == BoardColor::WHITE)
        {
            // if it's white, we move from further down the board backwards to possible king position
            startingY = rank + 2;
            yIncrement = -4;
        }
        else
        {
            // if it's black, we move from further up the board forward to possible king position
            startingY = rank - 2;
            yIncrement = 4;
        }

        // use kingess to determine number of rows to check
        int rowsToCheck = 1; // default as non-king
        if (piece.type() == PieceType::QUEEN)
            rowsToCheck = 2;

        // iterate over the four spaces where normal (non-jumping) moves are possible
        for (int x = file - 2; x <= file + 2; x += 4)
        {
            // go over the rows (or row) (we iterate the number of times determined by the kingess above)
            int y = startingY - yIncrement; // add this so we can add the normal increment before the boundary checks in the loop
            for (int i = 0; i < rowsToCheck; i++)
            {
                // increment y if we need to (this will have no effect if we only run one iteration)
                y += yIncrement;

                // check for going off end of board, in which case just skip this iteration (we may do this twice if at a corner)
                if (isOverEdge(x, y))
                    continue;

                // don't try to go backward to our old move start so we don't get in infinite recursion loops
                if (precedingMove != Move::NO_MOVE &&
                    static_cast<File>(x) == precedingMove.from().file() &&
                    static_cast<Rank>(y) == precedingMove.from().rank())
                    continue;

                // test if there is a different-colored piece between us (at the average of our position) and the starting point
                // AND that there's no piece in the planned landing space (meaning we can possible jump there)
                Piece betweenPiece = getPieceAt((file + x) / 2, (rank + y) / 2);
                if (betweenPiece != Piece::NONE &&
                    (betweenPiece.color() == BoardColor::WHITE) != (colorToMove == BoardColor::WHITE) &&
                    getPieceAt(x, y) == Piece::NONE)
                {
                    // in which case, add a move here, and note that it is a jump (we may be following some other jumps)
                    Move jumpingMove = Move::make(origin,
                                                  Square(static_cast<File>(x), static_cast<Rank>(y)),
                                                  piece.type());

                    for (const auto &sq : precedingMove.felledSquares)
                    {
                        jumpingMove.felledSquares.push_back(sq);
                    }
                    jumpingMove.felledSquares.push_back(Square(static_cast<File>((file + x) / 2),
                                                               static_cast<Rank>((rank + y) / 2)));

                    // then add it to our list
                    moves.push_back(jumpingMove);

                    // find possible subsequent moves recusivly
                    std::vector<Move> subsequentMoves = getAvailablePieceJumps(piece, jumpingMove.to(), jumpingMove.from(), jumpingMove);

                    // add these moves to our list if they exist, otherwise just move on to other possibilities
                    moves.insert(moves.end(), subsequentMoves.begin(), subsequentMoves.end());
                }
            }
        }
        moves.shrink_to_fit();
        return moves;
    }

    Movelist getAvailableMoves()
    {
        Movelist moves;

        for (int file = 0; file < BOARD_SIZE; ++file)
        {
            for (int rank = 0; rank < BOARD_SIZE; ++rank)
            {
                const Piece piece = getPieceAt(file, rank);
                if (piece.color() == colorToMove)
                {

                    std::vector<Move> moveVector = getAvailablePieceMoves(piece, Square(static_cast<File>(file), static_cast<Rank>(rank)));

                    for (const auto &move : moveVector)
                    {
                        moves.add(move);
                    }
                }
            }
        }
        if (
            std::ranges::all_of(moves, [](const Move &m)
                                { return m.felledSquares.empty(); }))
        {
            return moves;
        }
        else
        {
            Movelist availableMoves;
            for (const auto &m : moves)
                if (!m.felledSquares.empty())
                    availableMoves.add(m);
            return availableMoves;
        }
    }

    /**
     * @return Returns true if the given coordinates are over the edge the board
     * @param x The x coordinate of the position
     * @param y The y coordinate of the position
     */
    bool isOverEdge(int x, int y)
    {
        return (x < 0 || x >= BOARD_SIZE ||
                y < 0 || y >= BOARD_SIZE);
    };

private:
    Piece boardArray[BOARD_SIZE][BOARD_SIZE];
    BoardColor colorToMove = BoardColor::WHITE;

    /**
     * Sets the space at these coordinates to the given Piece object.
     * @param x The x position of the Piece
     * @param y The y position of the Piece
     * @param piece The Piece to put in this space, but can be null to make the space empty
     */
    void setPieceAt(int x, int y, Piece piece)
    {
        this->boardArray[y][x] = piece;
    }
};

class CheckersGame : public BoardGame
{
private:
    CheckersBoard checkersBoard;

    void makeMove(Move move) override
    {
        checkersBoard.applyMoveToBoard(move);
        for (const auto &felledSquare : move.felledSquares)
        {
            setIncorrectSquare(felledSquare);
        }
        updateAvailableMoves();
    }
    void updateAvailableMoves() override
    {
        moves = checkersBoard.getAvailableMoves();
    }

public:
    CheckersGame(Board &board,
                 sensors_t &sensors)
        : BoardGame(board, sensors) {}

    void start() override
    {
        isGameStarted = true;
        updateAvailableMoves();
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

        board.display();
    }
    Piece getPieceAt(Square square) override { return checkersBoard.getPieceAt(square.file(), square.rank()); }
};