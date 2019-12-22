#include "pch.h"
#include "MoverTypes.h"

using namespace Utils;

bool DiagonalMover::isValidMove(int* oldPos, int* newPos)
{
	return absdDiff(oldPos, newPos, 0) == absdDiff(oldPos, newPos, 1);
}
void DiagonalMover::probe(const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		std::string binary = std::bitset<8>(cycle).to_string();
		int i = this->position[0];
		int j = this->position[1];
		int probingPosition[2] = { i, j };

		for (i, j; i < 8 & i >= 0 & j < 8 & j >= 0 & board[probingPosition].piece == nullptr; crementFuncs[char2Int(binary[6])](i), crementFuncs[char2Int(binary[7])](j))
			this->possible_moves->push_back({ i, j });

		if (board[probingPosition].piece != nullptr && board[probingPosition].piece->getPlayer() != this->getPlayer())
			possible_moves->push_back({ i, j });
	}
}
// --------------
bool StraightMover::isValidMove(int* oldPos, int* newPos)
{
	int dimDiffs[2] = { difference(oldPos, newPos,0), difference(oldPos, newPos,1) };
	return (dimDiffs[0] == 0 || dimDiffs[1] == 0) ? 1 : 0;
}
void StraightMover::probe(const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		int i = this->position[0];
		int j = this->position[1];
		int probingPosition[2] = { i, j };

		for (i, j; i < 8 & i >= 0 & j < 8 & j >= 0 & board[probingPosition].piece == nullptr; crementFuncs[cycle / 2](probingPosition[cycle % 2]))
			this->possible_moves->push_back({ i, j });

		if (board[probingPosition].piece != nullptr && board[probingPosition].piece->getPlayer() != this->getPlayer())
			possible_moves->push_back({ i, j });
	}
}