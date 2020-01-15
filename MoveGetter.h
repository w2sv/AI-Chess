#pragma once
#include <assert.h>


#include "Pieces/MoverTypes.h"
#include "Pieces/PieceTypes/King.h"
#include "Pieces/PieceTypes/Knight.h"
#include "Pieces/PieceTypes/Pawn.h"

#include "Board.h"
#include "Position.h"

#include "Window.h" // !

class MoveGetter
{
public:
	static void getMoves(const Position& piecePosition, Board& board);
};