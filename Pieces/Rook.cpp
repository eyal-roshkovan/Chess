#include "Rook.h"

Rook::Rook(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col)
{
}

bool Rook::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    if (position.row == _position.row || position.col == _position.col)
    {
        return getColorAtPos(position) != _color;
    }
    return false;
}

bool Rook::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    if (position.row == _position.row)
    {
        int direction = position.col > _position.col ? 1 : -1;
        for (int col = _position.col + direction; col != position.col; col += direction)
        {
            if (getColorAtPos(Position{_position.row, col}) != NONE)
                return false;
        }
        return true;
    }
    else if (position.col == _position.col)
    {
        int direction = position.row > _position.row ? 1 : -1;
        for (int i = _position.row + direction; i != position.row; i += direction)
            if (getColorAtPos(Position{i + direction, _position.col}) != NONE)
                return false;
        return true;
    }
    return false;
}