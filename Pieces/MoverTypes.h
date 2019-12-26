#pragma once
#include <bitset>
#include <iostream>

#include "../Utils.h"
#include "../Board.h"
#include "../Position.h"
#include "Piece.h"

class StraightMover
{
public:
	void iterate(Position& probingPosition, const int& cycle);

	void probe(const Position& piecePosition, Board& board);
};

class DiagonalMover
{
public:
	void iterate(Position& probingPosition, const int& cycle);

	void probe(const Position& piecePosition, Board& board);
};