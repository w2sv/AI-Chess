#pragma once
#include "Piece.h"
#include "MoverTypes.h"
#include "Utils.h"

using namespace Utils;

class Queen : public DiagonalMover, public StraightMover
{
public:
	Queen(int& player);
	void getMoves(const Board& board);
};

class Rook : public StraightMover
{
public:
	Rook(int& player);
	void getMoves(const Board& board);
};

class Bishop : public DiagonalMover
{
public:
	Bishop(int& player);
	void getMoves(const Board& board);
};

class Knight : public Piece
{
public:
	Knight(int& player);
	void getMoves(const Board& board);
};

class Pawn : public Piece
{
private:
	Utils::crementByFunc crByFc;
public:
	Pawn(int& player);
	void getMoves(const Board& board);
};

