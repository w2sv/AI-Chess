#pragma once
#include "pch.h"
#include "PieceTypes.h"

// king missing

Queen::Queen(int& player)
	: Piece("Queen", player, 10) {}

void Queen::getMoves(const Board& board)
{
	DiagonalMover::probe(board);
	StraightMover::probe(board);
}



// --------------
// ROOK
Rook::Rook(int& player)
	: Piece("Rook", player, 8) {}

void Rook::getMoves(const Board& board)
{
	probe(board);
}


// ---------------
Bishop::Bishop(int& player)
	: Piece("Bishop", player, 5) {}


void Bishop::getMoves(const Board& board)
{
	DiagonalMover::probe(board);
}


// ----------------
Knight::Knight(int& player)
	: Piece("Night", player, 5) {}

void Knight::getMoves(const Board& board)
{
	for (int(longstep) = 1; longstep < 3; longstep++)
	{
		for (int(horsign) = 1; horsign < 3; horsign++)
		{
			funcType horizontal_direction = crementByFuncs[horsign];
			for (int(vertsign) = 1; vertsign < 3; vertsign++)
			{
				funcType vertical_direction = crementByFuncs[vertsign];
				int destination[2] = { horizontal_direction(this->i, longstep), vertical_direction(this->j, -1 * longstep + 3) };
			}
		}
	}
}


// -----------------
Pawn::Pawn(int& player)
{
	this->crByFc = crementByFuncs[player];
	Piece("Pawn", player, 2);
}
void Pawn::doubleStride(const Board& board)
{
	if (!this->draws)
	{
		int dims[2] = { this->i, this->j };
		for (int(i) = 0; i < 2; i++)
		{
			dims[1] = crByFunc(dims[1], 1);
			if board[dims] != nullptr
				return;
		}
		this->possible_moves->push_back(dims);
	}
}
void Pawn::getMoves(const Board& board)
{
	// diagonal taking 
	for (int(horSign) = 0; horSign < 2; horSign++)
	{
		int dest[2] = { crementByFuncs[horSign](this->i, 1),playerCorrCrementFunc(this->j,1) };
		if (isEnemy(board, dest))
			add2PosVec(dest);
	}
}