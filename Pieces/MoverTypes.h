#pragma once
#include <bitset>
#include <utility>

#include "Piece.h"
#include "../Utils.h"

class Board;

class Mover
{
public:
	virtual bool isValidMove(int* oldPos, int* newPos) = 0;
	virtual void probe(const Board& board) = 0;
};

class DiagonalMover : public Mover, public Piece
{
protected:
	DiagonalMover(const std::string& name, const bool& player, const int& worth)
		: Piece(name, player, worth) {}
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};

class StraightMover : public Mover, public Piece
{
protected:
	StraightMover(const std::string& name, const bool& player, const int& worth)
		: Piece(name, player, worth) {}
	StraightMover() = default;
public:
	bool isValidMove(int* oldPos, int* newPos) override;
	void probe(const Board& board) override;
};