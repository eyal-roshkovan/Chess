#include "Board.h"
#include "Pieces\Pawn.h"
#include "Pieces\Rook.h"
#include "Pieces\King.h"
#include "Pieces\Queen.h"
#include "Pieces\Bishop.h"
#include "Pieces\Knight.h"
#include "Pieces\NullPiece.h"
#include <cstring>
#include <iostream>

Board::Board(Player *p1, Player *p2)
{
    // initialize board to nullptr
    for (int r = 0; r < BOARD_SIZE; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c)
            _brd[r][c] = nullptr;

    _lastSrcRow = _lastSrcCol = _lastDstRow = _lastDstCol = -1;

    for (int i = 0; i < BOARD_SIZE; ++i)
    {
        _brd[1][i] = new Pawn(p1, WHITE, 'P', 1, i); // White pawns
        p1->addPiece(_brd[1][i]);

        _brd[6][i] = new Pawn(p2, BLACK, 'p', 6, i); // Black pawns
        p2->addPiece(_brd[6][i]);
    }

    _brd[0][0] = new Rook(p1, WHITE, 'R', 0, 0);
    _brd[0][7] = new Rook(p1, WHITE, 'R', 0, 7);
    p1->addPiece(_brd[0][0]);
    p1->addPiece(_brd[0][7]);

    _brd[7][0] = new Rook(p2, BLACK, 'r', 7, 0);
    _brd[7][7] = new Rook(p2, BLACK, 'r', 7, 7);
    p2->addPiece(_brd[7][0]);
    p2->addPiece(_brd[7][7]);

    _brd[0][1] = new Knight(p1, WHITE, 'N', 0, 1);
    _brd[0][6] = new Knight(p1, WHITE, 'N', 0, 6);
    p1->addPiece(_brd[0][1]);
    p1->addPiece(_brd[0][6]);

    _brd[7][1] = new Knight(p2, BLACK, 'n', 7, 1);
    _brd[7][6] = new Knight(p2, BLACK, 'n', 7, 6);
    p2->addPiece(_brd[7][1]);
    p2->addPiece(_brd[7][6]);

    _brd[0][2] = new Bishop(p1, WHITE, 'B', 0, 2);
    _brd[0][5] = new Bishop(p1, WHITE, 'B', 0, 5);
    p1->addPiece(_brd[0][2]);
    p1->addPiece(_brd[0][5]);

    _brd[7][2] = new Bishop(p2, BLACK, 'b', 7, 2);
    _brd[7][5] = new Bishop(p2, BLACK, 'b', 7, 5);
    p2->addPiece(_brd[7][2]);
    p2->addPiece(_brd[7][5]);

    King *whiteKing = new King(p1, WHITE, 'K', 0, 4);
    p1->addPiece(whiteKing);

    King *blackKing = new King(p2, BLACK, 'k', 7, 4);
    p2->addPiece(blackKing);

    p1->setKing(whiteKing);
    _brd[0][4] = whiteKing;
    p2->setKing(blackKing);
    _brd[7][4] = blackKing;

    _brd[0][3] = new Queen(p1, WHITE, 'Q', 0, 3);
    p1->addPiece(_brd[0][4]);

    _brd[7][3] = new Queen(p2, BLACK, 'q', 7, 3);
    p2->addPiece(_brd[7][3]);

    for (int r = 2; r < 6; ++r)
        for (int c = 0; c < BOARD_SIZE; ++c)
            _brd[r][c] = new NullPiece(r, c);

    lastPiece = nullptr;
}

Board::~Board()
{
    for (int r = 0; r < BOARD_SIZE; ++r)
    {
        for (int c = 0; c < BOARD_SIZE; ++c)
        {
            if (_brd[r][c] != nullptr)
                delete _brd[r][c];
        }
    }
    if (lastPiece != nullptr)
    {
        delete lastPiece;
        lastPiece = nullptr;
    }
}

void Board::getString(char res[]) const
{
    for (int i = 0; i < BOARD_SIZE; ++i)
        for (int j = 0; j < BOARD_SIZE; ++j)
            res[i * BOARD_SIZE + j] = _brd[i][j]->getSign();
}

bool Board::isPieceOfPlayer(int row, int col, Player *pl) const
{
    // empty implementation returns false

    return _brd[row][col]->getPlayer() != nullptr && _brd[row][col]->getPlayer()->getColor() == pl->getColor();
}

bool Board::tryMove(int srcRow, int srcCol, int dstRow, int dstCol) const
{
    // empty implementation denies all moves
    auto colorCheck = [this](Position pos)
    {
        return this->getColorAtPos(pos.row, pos.col);
    };
    return _brd[srcRow][srcCol]->isLegalMove(Position{dstRow, dstCol}, colorCheck) &&
           _brd[srcRow][srcCol]->isWayFree(Position{dstRow, dstCol}, colorCheck);
}

void Board::Move(int srcRow, int srcCol, int dstRow, int dstCol)
{
    if (lastPiece != nullptr)
        delete lastPiece;

    _lastSrcRow = srcRow;
    _lastSrcCol = srcCol;
    _lastDstRow = dstRow;
    _lastDstCol = dstCol;
    lastPiece = _brd[dstRow][dstCol];
    _brd[dstRow][dstCol] = _brd[srcRow][srcCol];
    _brd[dstRow][dstCol]->setPosition(dstRow, dstCol);
    _brd[srcRow][srcCol] = new NullPiece(srcRow, srcCol);
    if (lastPiece->getPlayer() != nullptr)
        lastPiece->getPlayer()->removePiece(lastPiece);
}

void Board::undoLastMove()
{
    _brd[_lastSrcRow][_lastSrcCol] = _brd[_lastDstRow][_lastDstCol];
    _brd[_lastDstRow][_lastDstCol] = lastPiece;
    _brd[_lastSrcRow][_lastSrcCol]->setPosition(_lastSrcRow, _lastSrcCol);
    _brd[_lastDstRow][_lastDstCol]->setPosition(_lastDstRow, _lastDstCol);
    if (lastPiece->getPlayer() != nullptr)
        lastPiece->getPlayer()->addPiece(lastPiece);
    lastPiece = nullptr;
}

Color Board::getColorAtPos(int row, int col) const
{
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        return NONE;

    Piece *piece = _brd[row][col];
    if (piece->getPlayer() == nullptr)
        return NONE;

    return piece->getColor();
}