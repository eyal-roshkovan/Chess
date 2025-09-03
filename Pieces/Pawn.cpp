#include "Pawn.h"

Pawn::Pawn(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col)
{
}

bool Pawn::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    if (_position.col == position.col) // moving forward
    {
        if (_color == WHITE) // white pawns move up the board (decreasing row)
        {
            if (getColorAtPos(Position{_position.row + 1, _position.col}) != NONE) // cannot move forward into occupied square
                return false;
            if (position.row == _position.row + 1) // single step forward
                return true;
            if (_position.row == 1 && position.row == 3 && getColorAtPos(position) == NONE) // initial double step
                return true;
        }
        else // black pawns move down the board (increasing row)
        {
            if (getColorAtPos(Position{_position.row - 1, _position.col}) != NONE) // cannot move forward into occupied square
                return false;
            if (position.row == _position.row - 1) // single step forward
                return true;
            if (_position.row == 6 && position.row == 4 && getColorAtPos(position) == NONE) // initial double step
                return true;
        }
    }
    else if (abs(_position.col - position.col) == 1) // capturing diagonally
    {
        if (_color == WHITE && position.row == _position.row + 1 && getColorAtPos(position) == BLACK) // white captures diagonally up
            return true;
        else if (_color == BLACK && position.row == _position.row - 1 && getColorAtPos(position) == WHITE) // black captures diagonally down
            return true;
    }
    return false;
}

bool Pawn::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{

    // Pawns cannot jump over pieces, so we only need to check the square directly in front for single moves
    if (_position.col == position.col)
    { // moving forward
        if (_color == WHITE)
        { // white pawns move up the board (decreasing row)
            if (position.row == _position.row + 1)
            {                                           // single step forward
                return getColorAtPos(position) == NONE; // must be empty
            }
            if (_position.row == 1 && position.row == 3)
            {                                                                                                                // initial double step
                return getColorAtPos(Position{2, position.col}) == NONE && getColorAtPos(Position{3, position.col}) == NONE; // both squares must be empty
            }
        }
        else
        { // black pawns move down the board (increasing row)
            if (position.row == _position.row - 1)
            {                                           // single step forward
                return getColorAtPos(position) == NONE; // must be empty
            }
            if (_position.row == 6 && position.row == 4)
            {                                                                                                                // initial double step
                return getColorAtPos(Position{5, position.col}) == NONE && getColorAtPos(Position{4, position.col}) == NONE; // both squares must be empty
            }
        }
    }
    else if (abs(_position.col - position.col) == 1)
    {                                                             // capturing diagonally
        if (_color == WHITE && position.row == _position.row + 1) // white captures diagonally up
            return getColorAtPos(position) == BLACK;              // must be occupied by opponent
        if (_color == BLACK && position.row == _position.row - 1) // black captures diagonally down
            return getColorAtPos(position) == WHITE;              // must be occupied by opponent
    }
    return false;
}