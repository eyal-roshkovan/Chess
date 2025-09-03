#pragma once

#include "Piece.h"

class Rook : virtual public Piece
{
public:
	Rook(Player *, Color color, char sign, int row, int col);
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc &) const;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc &) const;

private:
};