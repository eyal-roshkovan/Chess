#pragma once

#include <vector>
#include "Pieces\Piece.h"
#include <string>
#include <functional>
using std::string;

class Piece;
class King;
class Position;
using ColorCheckFunc = std::function<Color(Position)>;

class Player
{
public:
	Player(King *myKing);
	~Player();
	King *getKing() const;
	void setKing(King *myKing);
	Color getColor() const;
	void addPiece(Piece *p);
	void removePiece(Piece *p);
	bool isThreateningOtherKing(const Position &otherKingPos, const ColorCheckFunc &getColorAtPos) const;

private:
	King *_myKing;
	std::vector<Piece *> *_myPieces;
};
