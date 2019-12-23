#pragma once
#include <utility>
#include "../Piece.h"
#include "../../Utils.h"

class Board;

using namespace Utils;

class Pawn : public Piece
{
private:
	crementByFunc playerCorrespondingCremention;

	void diagonalTaking(const Board& board);
	bool doubleStride(const Board& board);
	void advance(const Board& board);

public:
	Pawn(const bool& player);
	void getMoves(const Board& board);
};