#pragma once
#include "Board.h"
#include "MoveGetter.h"

void computeMoveVecs(Board& board)
{
	PieceMap::iterator it;
	for (int(player) = 0; player < 2; player++)
	{
		for (it = board.pieceMaps[player].begin(); it != board.pieceMaps[player].end(); it++)
			MoveGetter::getMoves(it->second, board);
	}


}