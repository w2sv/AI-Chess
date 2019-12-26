#pragma once
#include <bitset>
#include <iostream>

#include "../Utils.h"
#include "../Board.h"
#include "../Position.h"
#include "Piece.h"

class Mover
{
protected:
	virtual void iterate(Position& probingPosition, const int& cycle) = 0;
public:
	void probe(const Position& piecePosition, Board& board);
};

class StraightMover : public Mover
{
private:
	void iterate(Position& probingPosition, const int& cycle);
};

class DiagonalMover : public Mover
{
private:
	void iterate(Position& probingPosition, const int& cycle);
};