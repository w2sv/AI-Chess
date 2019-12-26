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
	crementByFunc playerCorrespondingCremention;

	void diagonalTaking(const Position& position, Board& board);
	bool doubleStride(const Position& position, Board& board);
	void advance(const Position& position, Board& board);

public:
	void probe(const Position& position, Board& board);
};