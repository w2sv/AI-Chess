#pragma once
#include <utility>
#include "../Piece.h"
#include "../../Position.h"
#include "../../Board.h"
#include "../../Utils.h"

using namespace Utils;

class Pawn
{
private:
	Position position;
	Piece* piece;
	Board board;

	crementByFunc playerCorrespondingCremention;

	void diagonalTaking(const Board& board);
	bool doubleStride(const Board& board);
	void advance(const Board& board);

public:
	Pawn(const Position& position, Piece* piece, const Board& board);
	void probe();
};