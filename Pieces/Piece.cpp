#include "Piece.h"
#include <string>
#include <iostream>
#include "NullPiece.h"
#include <string>
using std::string;

Piece::Piece(Player *pl, Color color, char sign, int row, int col) : _player(pl), _color(color), _sign(sign)
{
	_position = Position{row, col};
}

char Piece::getSign() const
{
	return _sign;
}

Player *Piece::getPlayer() const
{
	return _player;
}

void Piece::setPosition(int row, int col)
{
	_position = Position{row, col};
}

bool Piece::isThreateningKing(const Position &kingPosition, const ColorCheckFunc &getColorAtPos) const
{
	return isLegalMove(kingPosition, getColorAtPos) && isWayFree(kingPosition, getColorAtPos);
}

/*

bool Piece::isWayFree(int dstRow, int dstCol, ColorCheckFunc) const
{
	Piece **matBoard = _brd->getBoard();
	Piece *currPiece = NULL;
	int i, j;
	// move on the col only
	if (_position.row == dstRow)
	{
		int startCol = _position.col < dstCol ? _position.col : dstCol;
		int endCol = _position.col < dstCol ? dstCol : _position.col;

		for (j = startCol + 1; j < endCol; ++j)
		{
			currPiece = *(matBoard + _position.row * BOARD_SIZE + j);

			// if there is player that own the piece
			if (currPiece->getPlayer() != NULL)
			{
				return false;
			}
		}

		return true;
	}

	// move on the rows only
	if (_position.col == dstCol)
	{
		int startRow = _position.row < dstRow ? _position.row : dstRow;
		int endRow = _position.row < dstRow ? dstRow : _position.row;

		for (i = startRow + 1; i < endRow; ++i)
		{
			currPiece = *(matBoard + i * BOARD_SIZE + _position.col);

			// if there is player that own the piece
			if (currPiece->getPlayer() != NULL)
			{
				return false;
			}
		}

		return true;
	}

	// check diagonal move
	int startRow = dstRow < _position.row ? dstRow : _position.row;
	int endRow = dstRow < _position.row ? _position.row : dstRow;
	int startCol;

	int num = 1;
	if (_position.row < dstRow)

	{
		startCol = _position.col;
		if (_position.col > dstCol)
		{
			num = -1;
		}
	}
	else
	{
		startCol = dstCol;
		if (_position.col < dstCol)
		{
			num = -1;
		}
	}

	for (i = startRow + 1, j = startCol + num; i < endRow; ++i)
	{
		currPiece = *(matBoard + i * 8 + j);

		// check if the board in the place contains null piece
		if (currPiece->getPlayer() != NULL)
		{
			return false;
		}
		j += num;
	}

	return true;
}
*/
void Piece::capture(Piece *other)
{
	other->_player->removePiece(other);
	other = new NullPiece(other->_position.row, other->_position.col);
}

void Piece::switchPlaces(Piece *other)
{
	Position tempPos = _position;
	_position = other->_position;
	other->_position = tempPos;
}