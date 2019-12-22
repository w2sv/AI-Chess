#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"

class Queen : public DiagonalMover, public StraightMover, public Piece
{
public:
	Queen(int& player, Position position)
		: Piece("Queen", player, 10, position) {}

	void getMoves(const Board& board)
	{
		DiagonalMover::probe(board);
		StraightMover::probe(board);
	}
};