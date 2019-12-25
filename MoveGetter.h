#pragma once

#include "Utils.h"
#include "Pieces/PieceTypes.h"

class Board;

class MoveGetter
{
private:
	Board board;
	Position piecePosition;
	Piece* piece;

public:
	MoveGetter(const Board& board, const Position& piecePosition);
	void getMoves();
};

