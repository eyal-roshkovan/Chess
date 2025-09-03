#include "Bishop.h"
#include <cmath>
#include <iostream>

Bishop::Bishop(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col)
{
}

bool Bishop::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    std::cout << (abs(position.row - _position.row) == abs(position.col - _position.col) && getColorAtPos(position) != _color) << std::endl;
    return abs(position.row - _position.row) == abs(position.col - _position.col) && getColorAtPos(position) != _color;
}

bool Bishop::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    int rowDiff = position.row - _position.row;
    int colDiff = position.col - _position.col;

    // Must be diagonal, otherwise invalid (could also leave this check in isLegalMove only)
    if (abs(rowDiff) != abs(colDiff))
        return false;

    int rowStep = (rowDiff > 0) ? 1 : -1;
    int colStep = (colDiff > 0) ? 1 : -1;

    int row = _position.row + rowStep;
    int col = _position.col + colStep;

    // Stop before destination
    while (row != position.row && col != position.col)
    {
        if (getColorAtPos(Position{row, col}) != NONE)
            return false;

        row += rowStep;
        col += colStep;
    }

    return true;
}