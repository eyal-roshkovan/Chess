#include "King.h"

King::King(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col)
{
}

bool King::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    return true;
}

bool King::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    return abs(position.col - _position.col) <= 1 && abs(position.row - _position.row) <= 1 && getColorAtPos(position) != _color;
}

Position King::getPosition() const
{
    return _position;
}
