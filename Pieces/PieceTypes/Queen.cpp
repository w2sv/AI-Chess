#include "Queen.h"
#include "../../Board.h"

Queen::Queen(const bool& player)
	: Piece("Queen", player, 10) {}

void Queen::getMoves(const Board& board)
{
	diagonalProbing(board);
	straightProbing(board);
}

void Queen::diagonalProbing(const Board& board)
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

void Queen::straightProbing(const Board& board)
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