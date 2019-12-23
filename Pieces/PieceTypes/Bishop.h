#pragma once
#include "../MoverTypes.h"
#include "../../Board.h"

class Bishop : public DiagonalMover, public Piece
{
public:
	Bishop(const bool& player)
		: Piece("Bishop", player, 5) {}
	
	void getMoves(const Board& board)
	{
		DiagonalMover::probe(board);
	}
};