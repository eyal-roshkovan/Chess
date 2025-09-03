#pragma once
#include "Piece.h"
#include "Rook.h"
#include "Bishop.h"

class Queen : public Bishop, public Rook
{
public:
	Queen(Player *, Color color, char sign, int row, int col);
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc&) const;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc&) const;
	virtual bool isThreateningKing(const Position &kingPosition, const ColorCheckFunc &) const;

private:
};