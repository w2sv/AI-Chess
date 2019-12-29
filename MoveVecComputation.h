#pragma once
#include "Board.h"
#include "MoveGetter.h"

namespace Computer
{
	void computeMoveVecs(Board& board);

	void computeMoveVec(Board& board, const bool& player);
}
