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
private:
	Board board;
	Position piecePosition;
	Piece piece;

public:
	MoveGetter(Board board, Position piecePosition);
	void getMoves();
};

