#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"
#include "../../Board.h"

class Rook : public StraightMover, public Piece
{
public:
	Rook(const bool& player)
		: Piece("Rook", player, 8) {}
	
	void getMoves(const Board& board)
	{
		probe(board);
	}
};