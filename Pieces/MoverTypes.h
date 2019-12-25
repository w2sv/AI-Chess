#pragma once
#include <bitset>

class Board;
#include "../Utils.h"

class StraightMover
{
protected:
	bool iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board);

	void probe(const Position& piecePosition, Piece* piece, const Board& board);
};

class DiagonalMover
{
protected:
	bool iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board);

	void probe(const Position& piecePosition, Piece* piece, const Board& board);
};