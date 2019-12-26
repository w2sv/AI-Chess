#pragma once
#include <iostream>
#include <assert.h>

#include "Pieces/PieceTypes.h"
#include "Board.h"
#include "Position.h"

class MoveGetter
{
public:
	static void getMoves(const Position& piecePosition, Board& board);
};

