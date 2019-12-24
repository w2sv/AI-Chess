#include "MoverTypes.h"
#include "../Board.h"

using namespace Utils;

bool DiagonalMover::isValidMove(int* oldPos, int* newPos)
{
	return absdDiff(oldPos, newPos, 0) == absdDiff(oldPos, newPos, 1);
}
void DiagonalMover::probe(const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		// determine cremention, i.e. moving direction by indexing binary of current cycle number; 0: 0,0, 1: 0,1 2: 1,0, 3: 1,1
		std::string binary = std::bitset<8>(cycle).to_string();
	
		Position probingPosition = this->position;
		int& i = probingPosition.first; int& j = probingPosition.second;

		// append as long as within board bounds, not confronting piece of any kind
		for (i, j; (i < 8) & (i >= 0) & (j < 8) & (j >= 0) & board[probingPosition].piece == nullptr; crementFuncs[char2Int(binary[6])](i), crementFuncs[char2Int(binary[7])](j))
			add2MoveVec(probingPosition);

		// append if piece came across pertaining to opponent
		if (board[probingPosition].piece != nullptr && board.isOpponent(probingPosition, this->player))
			add2MoveVec(probingPosition);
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
		Position probingPosition = this->position;
		int& i = probingPosition.first; int& j = probingPosition.second;

		// 0: 0, -1; 1: 0, 1; 2: -1, 0; 3: 1, 0
		int iterationVarInd = cycle % 2 == 0 ? probingPosition.first : probingPosition.second; // better way to be found

		for (i, j; i < 8 & i >= 0 & j < 8 & j >= 0 & board[probingPosition].piece == nullptr; crementFuncs[cycle / 2](iterationVarInd))
			add2MoveVec(probingPosition);

		if (board[probingPosition].piece != nullptr && board.isOpponent(probingPosition, this->player))
			add2MoveVec(probingPosition);
	}
}