#pragma once
#include "Board.h"
#include "Utils.h"
#include "MoverTypes.h"

class MoveGetter : public StraightMover, public DiagonalMover
{
private:
	Board board;
	Position piecePosition;

public:
	MoveGetter(const Board& board, const Position& piecePosition);
};

