#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"

class Board;

class Queen : public virtual DiagonalMover, public virtual StraightMover
{
public:
	Queen(const bool& player);

	void getMoves(const Board& board);
};