#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"
#include "../../Board.h"

class Queen : public DiagonalMover, public StraightMover, public Piece
{
public:
	Queen(const bool& player)
		: Piece("Queen", player, 10) {}

	void getMoves(const Board& board)
	{
		DiagonalMover::probe(board);
		StraightMover::probe(board);
	}
};