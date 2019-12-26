#pragma once

#include "Pieces/PieceTypes.h"
#include "Utils.h"
#include "Board.h"
#include "Position.h"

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

