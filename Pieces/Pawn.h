#pragma once

#include "Piece.h"

class Pawn : public Piece
{
public:
	Pawn(Player *, Color color, char sign, int row, int col);
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc &) const;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc &) const;

private:
};