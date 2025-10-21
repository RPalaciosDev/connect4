#include "Connect4.h"
#include <algorithm>

Connect4::Connect4() : Game()
{
    _grid = new Grid(7, 6); // Connect 4 is 7 columns, 6 rows
}

Connect4::~Connect4()
{
    delete _grid;
}

void Connect4::setUpBoard()
{
    setNumberOfPlayers(2);
    _gameOptions.rowX = 7;
    _gameOptions.rowY = 6;

    // Initialize all squares
    _grid->initializeSquares(80, "boardsquare.png");

    // Enable all squares for Connect 4
    _grid->forEachSquare([&](ChessSquare *square, int x, int y)
                         { _grid->setEnabled(x, y, true); });

    // Set AI player (yellow player)
    if (gameHasAI())
    {
        setAIPlayer(AI_PLAYER);
    }

    startGame();
}

Bit *Connect4::createPiece(int pieceType)
{
    Bit *bit = new Bit();
    bool isRed = (pieceType == RED_PIECE);
    bit->LoadTextureFromFile(isRed ? "red.png" : "yellow.png");
    bit->setOwner(getPlayerAt(isRed ? RED_PLAYER : YELLOW_PLAYER));
    bit->setGameTag(pieceType);
    return bit;
}

bool Connect4::actionForEmptyHolder(BitHolder &holder)
{
    ChessSquare *square = static_cast<ChessSquare *>(&holder);
    int col = square->getColumn();

    // Find the lowest empty spot in this column
    ChessSquare *targetSquare = nullptr;
    for (int row = 5; row >= 0; row--)
    { // Start from bottom row
        ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col, row));
        if (checkSquare && !checkSquare->bit())
        {
            targetSquare = checkSquare;
            break;
        }
    }

    if (!targetSquare) { return false; } // Column is full

    // Start at top square
    ChessSquare *topSquare = static_cast<ChessSquare *>(_grid->getSquare(col, 0));

    // Create piece and set initial pos to topSquare pos
    Bit *piece = createPiece(getCurrentPlayer() == getPlayerAt(RED_PLAYER) ? RED_PIECE : YELLOW_PIECE);
    piece->setPosition(topSquare->getPosition());

    // set bit at the target square to prevent race condition
    targetSquare->setBit(piece);

    // Move from top to target
    piece->moveTo(targetSquare->getPosition());

    endTurn();
    return true;
}

bool Connect4::canBitMoveFrom(Bit &bit, BitHolder &src) { return false; }

bool Connect4::canBitMoveFromTo(Bit &bit, BitHolder &src, BitHolder &dst) { return false; }

void Connect4::bitMovedFromTo(Bit &bit, BitHolder &src, BitHolder &dst) { return; }

Player *Connect4::checkForWinner()
{
    // Check for 4 in a row (horizontal, vertical, diagonal)
    for (int col = 0; col < 7; col++)
    {
        for (int row = 0; row < 6; row++)
        {
            ChessSquare *square = static_cast<ChessSquare *>(_grid->getSquare(col, row));
            if (!square || !square->bit())
                continue;

            Player *player = square->bit()->getOwner();

            // Check horizontal (right)
            if (col <= 3)
            {
                bool win = true;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col + i, row));
                    if (!checkSquare || !checkSquare->bit() || checkSquare->bit()->getOwner() != player)
                    {
                        win = false;
                        break;
                    }
                }
                if (win)
                    return player;
            }

            // Check vertical (down)
            if (row <= 2)
            {
                bool win = true;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col, row + i));
                    if (!checkSquare || !checkSquare->bit() || checkSquare->bit()->getOwner() != player)
                    {
                        win = false;
                        break;
                    }
                }
                if (win)
                    return player;
            }

            // Check diagonal (down-right)
            if (col <= 3 && row <= 2)
            {
                bool win = true;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col + i, row + i));
                    if (!checkSquare || !checkSquare->bit() || checkSquare->bit()->getOwner() != player)
                    {
                        win = false;
                        break;
                    }
                }
                if (win)
                    return player;
            }

            // Check diagonal (down-left)
            if (col >= 3 && row <= 2)
            {
                bool win = true;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col - i, row + i));
                    if (!checkSquare || !checkSquare->bit() || checkSquare->bit()->getOwner() != player)
                    {
                        win = false;
                        break;
                    }
                }
                if (win)
                    return player;
            }
        }
    }

    return nullptr; // No winner yet
}

bool Connect4::checkForDraw()
{
    // Check if board is full (draw condition)
    for (int col = 0; col < 7; col++)
    {
        ChessSquare *topSquare = static_cast<ChessSquare *>(_grid->getSquare(col, 0));
        if (!topSquare || !topSquare->bit())
        {
            return false; // Board not full
        }
    }
    return true; // Board is full and no winner
}

void Connect4::stopGame()
{
    _grid->forEachSquare([](ChessSquare *square, int x, int y)
                         { square->destroyBit(); });
}

std::string Connect4::initialStateString()
{
    return "000000000000000000000000000000000000000000000000"; // Empty 7x6 board
}

std::string Connect4::stateString()
{
    return _grid->getStateString();
}

void Connect4::setStateString(const std::string &s)
{
    if (s.length() != 42)
        return; // 7x6 = 42 squares

    _grid->setStateString(s);

    // Recreate pieces from state
    size_t index = 0;
    _grid->forEachSquare([&](ChessSquare *square, int x, int y)
                         {
        if (index < s.length()) {
            int pieceType = s[index++] - '0';
            if (pieceType != 0) {
                Bit* piece = createPiece(pieceType);
                piece->setPosition(square->getPosition());
                square->setBit(piece);
            }
        } });
}

void Connect4::updateAI()
{
    // AI called when AI player's turn
    int bestMove = getBestMove();
    if (bestMove != -1)
    {
        // Has the AI act on the best
        ChessSquare *topSquare = static_cast<ChessSquare *>(_grid->getSquare(bestMove, 0));
        if (topSquare)
        {
            actionForEmptyHolder(*topSquare);
        }
    }
}

// uses negamax to get the next best move
int Connect4::getBestMove()
{
    // initialize with low vlaues to overwrite
    int bestScore = -10000;
    int bestMove = -1;

    // Try each column
    for (int col = 0; col < 7; col++)
    {
        if (isValidMove(col))
        {
            makeMove(col, YELLOW_PIECE);
            // color: +1 = AI (yellow), -1 = human (red)
            int score = -negamax(MAX_DEPTH - 1, -10000, 10000, -1);
            undoMove(col);

            if (score > bestScore)
            {
                bestScore = score;
                bestMove = col;
            }
        }
    }

    return bestMove;
}

int Connect4::negamax(int depth, int alpha, int beta, int color)
{
    // Checks if current position is winner
    Player *winner = checkForWinner();

    // returns score as factor of depth
    if (winner)
    {
        int val = winner->isAIPlayer() ? (1000 + depth) : (-1000 - depth);
        return color * val;
    }

    // if draw return neutral evaluation
    if (checkForDraw())
    {
        return 0;
    }

    // evaluate board and use play color as offset
    if (depth == 0)
    {
        return color * evaluateBoard();
    }

    // Initialize bestScore
    int bestScore = -10000;

    // iterate through columns and perform valid moves
    for (int col = 0; col < 7; col++)
    {
        if (isValidMove(col))
        {
            int pieceType = (color == 1) ? YELLOW_PIECE : RED_PIECE;
            makeMove(col, pieceType);

            // recursive negamx call
            int score = -negamax(depth - 1, -beta, -alpha, -color);

            // undoes previous move after returning
            undoMove(col);

            // track best score
            if (score > bestScore)
            {
                bestScore = score;
            }

            // raise best score
            if (score > alpha)
            {
                alpha = score;
            }

            // skip worse moves
            if (alpha >= beta)
            {
                break;
            }
        }
    }
    return bestScore;
}

// this needs to be taken out back
int Connect4::evaluateBoard()
{
    int score = 0;

    // Check all possible 4-in-a-row positions
    for (int col = 0; col < 7; col++)
    {
        for (int row = 0; row < 6; row++)
        {
            ChessSquare *square = static_cast<ChessSquare *>(_grid->getSquare(col, row));
            if (!square || !square->bit())
                continue;

            Player *player = square->bit()->getOwner();
            bool isAI = player->isAIPlayer();

            // Check horizontal (right)
            if (col <= 3)
            {
                int count = 1;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col + i, row));

                    if (checkSquare && checkSquare->bit() && checkSquare->bit()->getOwner() == player)
                    {
                        count++;
                    }
                    else
                    {
                        count = 0;
                        break;
                    }
                }
                if (count > 0)
                {
                    score += isAI ? count * count * 10 : -count * count * 10;
                }
            }

            // Check vertical (down)
            if (row <= 2)
            {
                int count = 1;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col, row + i));

                    if (checkSquare && checkSquare->bit() && checkSquare->bit()->getOwner() == player)
                    {
                        count++;
                    }
                    else
                    {
                        count = 0;
                        break;
                    }
                }
                if (count > 0)
                {
                    score += isAI ? count * count * 10 : -count * count * 10;
                }
            }

            // Check diagonal (down-right)
            if (col <= 3 && row <= 2)
            {
                int count = 1;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col + i, row + i));

                    if (checkSquare && checkSquare->bit() && checkSquare->bit()->getOwner() == player)
                    {
                        count++;
                    }
                    else
                    {
                        count = 0;
                        break;
                    }
                }
                if (count > 0)
                {
                    score += isAI ? count * count * 10 : -count * count * 10;
                }
            }

            // Check diagonal (down-left)
            if (col >= 3 && row <= 2)
            {
                int count = 1;
                for (int i = 1; i < 4; i++)
                {
                    ChessSquare *checkSquare = static_cast<ChessSquare *>(_grid->getSquare(col - i, row + i));

                    if (checkSquare && checkSquare->bit() && checkSquare->bit()->getOwner() == player)
                    {
                        count++;
                    }
                    else
                    {
                        count = 0;
                        break;
                    }
                }
                if (count > 0)
                {
                    score += isAI ? count * count * 10 : -count * count * 10;
                }
            }
        }
    }

    return score;
}

// Helpers for AI move making

bool Connect4::isValidMove(int col)
{
    if (col < 0 || col >= 7)
        return false;
    ChessSquare *topSquare = static_cast<ChessSquare *>(_grid->getSquare(col, 0));
    return topSquare && !topSquare->bit();
}

void Connect4::makeMove(int col, int pieceType)
{
    // Find the lowest empty spot in this column
    for (int row = 5; row >= 0; row--)
    {
        ChessSquare *square = static_cast<ChessSquare *>(_grid->getSquare(col, row));
        if (square && !square->bit())
        {
            Bit *piece = createPiece(pieceType);
            piece->setPosition(square->getPosition());
            square->setBit(piece);
            break;
        }
    }
}

void Connect4::undoMove(int col)
{
    // Remove the topmost piece in this column
    for (int row = 0; row < 6; row++)
    {
        ChessSquare *square = static_cast<ChessSquare *>(_grid->getSquare(col, row));
        if (square && square->bit())
        {
            square->destroyBit();
            break;
        }
    }
}
