#pragma once
#include "../MoverTypes.h"

class Board;

class Bishop : public DiagonalMover
{
public:
	Bishop(const bool& player);

	void getMoves(const Board& board);
};