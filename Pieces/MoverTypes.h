#pragma once
#include <bitset>
#include <utility>

#include "Piece.h"
#include "../Utils.h"

class Board;

class Mover
{
protected:
	virtual bool isValidMove(int* oldPos, int* newPos) = 0;
	virtual void probe(const Board& board) = 0;
public:
	virtual ~Mover() {}
};

class DiagonalMover : public Mover, public virtual  Piece
{
protected:
	using Piece::Piece;
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};

class StraightMover : public Mover, public virtual Piece
{
protected:
	using Piece::Piece;
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};