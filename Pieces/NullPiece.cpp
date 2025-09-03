#include "NullPiece.h"

NullPiece::NullPiece(int row, int col) : Piece(nullptr, NONE, '#', row, col)
{
}

bool NullPiece::isLegalMove(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
	return false;
}

bool NullPiece::isWayFree(const Position &position, const ColorCheckFunc &getColorAtPos) const
{
	// Example logic for diagonal movement
	// (You can adjust to match your Board implementation)
	return false;
}
