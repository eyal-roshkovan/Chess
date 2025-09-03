#include "Player.h"
#include "Pieces\King.h"
#include <algorithm>
#include <iostream>

Player::Player(King *myKing) : _myKing(myKing), _myPieces(new std::vector<Piece *>())
{
}

Player::~Player()
{
}

Color Player::getColor() const
{
	return _myKing->getColor();
}

King *Player::getKing() const
{
	return _myKing;
}

void Player::setKing(King *myKing)
{
	_myKing = myKing;
}

void Player::addPiece(Piece *p)
{
	_myPieces->push_back(p);
}

void Player::removePiece(Piece *p)
{
	auto it = std::find(_myPieces->begin(), _myPieces->end(), p);
	if (it != _myPieces->end())
	{
		_myPieces->erase(it);
	}
}

bool Player::isThreateningOtherKing(const Position &otherKingPos, const ColorCheckFunc &getColorAtPos) const
{
	for (const auto &piece : *_myPieces)
	{
		if (piece->getSign() == 'B' || piece->getSign() == 'b') // Skip bishops
			std::cout << "";

		if (piece->isThreateningKing(otherKingPos, getColorAtPos))
		{
			return true;
		}
	}
	return false;
}
