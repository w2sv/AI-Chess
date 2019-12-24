#include "Rook.h"
#include "../../Board.h"

Rook::Rook(const bool& player)
	: Piece("Rook", player, 8) {}

void Rook::probe(const Board& board)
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

void Rook::getMoves(const Board& board)
{
	probe(board);
}

