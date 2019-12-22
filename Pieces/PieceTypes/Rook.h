#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"

class Rook : public StraightMover, public Piece
{
public:
	Rook(int& player, Position position)
		: Piece("Rook", player, 8, position) {}
	
	void getMoves(const Board& board)
	{
		probe(board);
	}
};