#pragma once

#include "Piece.h"

class NullPiece : public Piece
{
public:
	NullPiece(int, int);
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc &) const;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc &) const;

private:
};