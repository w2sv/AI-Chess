#pragma once
#include <iostream>
#include <assert.h>

#include "Pieces/PieceTypes.h"
#include "Utils.h"
#include "Board.h"
#include "Position.h"
#include "Pieces/Piece.h"

class MoveGetter
{
public:
	static void getMoves(Board& board, const Position& piecePosition);
};

