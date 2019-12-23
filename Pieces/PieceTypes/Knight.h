#pragma once
#include "../Piece.h"
#include "../../Utils.h"

class Board;

using namespace Utils;

class Knight : public Piece
{
public:
	Knight(const bool& player);

	void getMoves(const Board& board);
};