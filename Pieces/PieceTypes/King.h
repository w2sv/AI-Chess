#pragma once
#include "../Piece.h"

class Board;

class King : public Piece
{
public:
	King(const bool& player);

	void getMoves(const Board& board);
};