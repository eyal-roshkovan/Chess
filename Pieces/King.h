#pragma once

#include "Piece.h"

class Piece;
class Player;
class Board;

class King : public Piece
{
public:
	King(Player *, Color color, char sign, int row, int col);
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc &) const;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc &) const;
	Position getPosition() const;

private:
};