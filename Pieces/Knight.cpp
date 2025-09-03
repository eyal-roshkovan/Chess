#include "Knight.h"

Knight::Knight(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col)
{
}

bool Knight::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    if (abs(position.row - _position.row) == 2 && abs(position.col - _position.col) == 1 && getColorAtPos(position) != _color)
        return true;

    if (abs(position.row - _position.row) == 1 && abs(position.col - _position.col) == 2 && getColorAtPos(position) != _color)
        return true;

    return false;
}

bool Knight::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    return true;
}