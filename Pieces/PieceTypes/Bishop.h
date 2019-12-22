#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"

class Bishop : public DiagonalMover, public Piece
{
public:
	Bishop(int& player, Position position)
		: Piece("Bishop", player, 5, position) {}
	void getMoves(const Board& board)
	{
		DiagonalMover::probe(board);
	}
};