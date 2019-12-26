#pragma once
#include <utility>
#include "../Piece.h"
#include "../../Position.h"
#include "../../Utils.h"
#include "../../Board.h"

using namespace Utils;

class Pawn
{
private:
	Position position;
	Piece* piece;
	Board board;

	crementByFunc playerCorrespondingCremention;

	void diagonalTaking();
	bool doubleStride();
	void advance();

public:
	Pawn(const Position& position, Board& board);
	void probe();
};