#pragma once
#include <bitset>

#include "Board.h"
#include "Utils.h"

class StraightMover
{
protected:
	bool iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board);

	void probe(const Position& piecePosition, const Board& board);
};

class DiagonalMover
{
protected:
	bool iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board);

	void probe(const Position& piecePosition, const Board& board);
};