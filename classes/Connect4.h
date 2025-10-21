#pragma once
#include "Game.h"

// NOTE: If Square class needs modifications to support colored squares for checkerboard pattern,
// add a method like setColor(ImVec4 color) to Square class

class Connect4 : public Game
{
public:
    Connect4();
    ~Connect4();

    // Required virtual methods from Game base class
    void        setUpBoard() override;
    Player*     checkForWinner() override;
    bool        checkForDraw() override;
    std::string initialStateString() override;
    std::string stateString() override;
    void        setStateString(const std::string &s) override;
    bool        actionForEmptyHolder(BitHolder &holder) override;
    bool        canBitMoveFrom(Bit &bit, BitHolder &src) override;
    bool        canBitMoveFromTo(Bit &bit, BitHolder &src, BitHolder &dst) override;
    void        stopGame() override;
    void        bitMovedFromTo(Bit &bit, BitHolder &src, BitHolder &dst) override;

    // AI methods
    void        updateAI() override;
    bool        gameHasAI() override { return true; } // Set to true when AI is implemented
    Grid*       getGrid() override { return _grid; }

private:
    // Helper methods
    Bit *createPiece(int pieceType);

    // AI methods
    int negamax(int depth, int alpha, int beta, int color);
    int evaluateBoard();
    bool isValidMove(int col);
    void makeMove(int col, int pieceType);
    void undoMove(int col);
    int getBestMove();

    // AI settings
    static const int MAX_DEPTH = 4; // Adjustable difficulty

    // Constants for piece types
    static const int EMPTY = 0;
    static const int RED_PIECE = 1;
    static const int YELLOW_PIECE = 2;

    // Player constants
    static const int RED_PLAYER = 0;
    static const int YELLOW_PLAYER = 1;

    // Board representation
    Grid *_grid;
};