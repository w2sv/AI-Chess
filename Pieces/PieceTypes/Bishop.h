#pragma once
#include "../Piece.h"

class Board;

class Bishop : public Piece
{
public:
	Bishop(const bool& player);

	void probe(const Board& board);
	void getMoves(const Board& board);
};