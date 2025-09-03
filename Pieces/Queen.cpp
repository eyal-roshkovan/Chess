#include "Queen.h"

Queen::Queen(Player *player, Color color, char sign, int row, int col)
    : Piece(player, color, sign, row, col), Rook(player, color, sign, row, col), Bishop(player, color, sign, row, col)
{
}

bool Queen::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    return Bishop::isLegalMove(position, getColorAtPos) || Rook::isLegalMove(position, getColorAtPos);
}

bool Queen::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
    return Bishop::isWayFree(position, getColorAtPos) || Rook::isWayFree(position, getColorAtPos);
}

bool Queen::isThreateningKing(const Position &kingPosition, const ColorCheckFunc &getColorAtPos) const
{
    if (Bishop::isLegalMove(kingPosition, getColorAtPos) && Bishop::isWayFree(kingPosition, getColorAtPos))
        return true;

    return Rook::isLegalMove(kingPosition, getColorAtPos) && Rook::isWayFree(kingPosition, getColorAtPos);
}