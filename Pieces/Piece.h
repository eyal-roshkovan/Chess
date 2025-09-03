#pragma once
#include "../Color.h"
#include "../Player.h"
#include "../Board.h"
#include "../Position.h"
#include <functional>

using ColorCheckFunc = std::function<Color(Position)>;

class Player;
class Board;

class Piece
{
public:
	Piece(Player *, Color color, char sign, int row, int col);

	char getSign() const;
	Player *getPlayer() const;
	Color getColor() const { return _color; }
	void setPosition(int row, int col);
	virtual ~Piece() = default;
	virtual bool isWayFree(const Position &position, const ColorCheckFunc &) const = 0;
	virtual bool isLegalMove(const Position &position, const ColorCheckFunc &) const = 0;
	virtual bool isThreateningKing(const Position &kingPosition, const ColorCheckFunc &) const;

protected:
	Player *_player; // not reference because can be null
	Color _color;
	Position _position;

private:
	char _sign;
	void capture(Piece *other);
	void switchPlaces(Piece *other);
};