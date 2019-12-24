#pragma once
#include "../Piece.h"

#include <bitset>

class Board;

class Queen : public Piece
{
public:
	Queen(const bool& player);

	void diagonalProbing(const Board& board);
	void straightProbing(const Board& board);

	void getMoves(const Board& board);
};