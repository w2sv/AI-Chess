#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"

class Board;

class Rook : public StraightMover, public Piece
{
public:
	Rook(const bool& player);
	void getMoves(const Board& board);
};
