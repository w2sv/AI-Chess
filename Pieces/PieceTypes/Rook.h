#pragma once
#include "../Piece.h"

class Board;

class Rook : public Piece
{
public:
	Rook(const bool& player);

	void probe(const Board& board);
	void getMoves(const Board& board);
};