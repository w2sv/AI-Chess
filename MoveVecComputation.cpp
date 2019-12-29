#include "MoveVecComputation.h"

void Computer::computeMoveVecs(Board& board)
{
	for (int(player) = 0; player < 2; player++)
		Computer::computeMoveVec(board, player);
}

void Computer::computeMoveVec(Board& board, const bool& player)
{
	PieceMap::iterator it;
	for (it = board.pieceMaps[player].begin(); it != board.pieceMaps[player].end(); it++)
		MoveGetter::getMoves(it->second, board);
}