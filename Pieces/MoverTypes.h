#pragma once
#include <bitset>
#include <utility>

#include "Piece.h"
#include "../Board.h"
#include "../Utils.h"

class Mover : public Piece
{
public:
	virtual bool isValidMove(int* oldPos, int* newPos) = 0;
	virtual void probe(const Board& board) = 0;
};

class DiagonalMover : public Mover
{
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};

class StraightMover : public Mover
{
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};