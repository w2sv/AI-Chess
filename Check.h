#pragma once
#include "Board.h"
#include "Utils.h"
#include "Position.h"
#include "MoveGetter.h"
#include "Window.h"

// !
#include <Windows.h>

class Check
{
public:
	static Piece* retrieveKing(const PieceMap& piecesEndangeredPlayer);

	static bool checkOffered(const bool& offeringPlayer, Piece* endangeredKing, Board& board);
	static bool checkMate(const bool& endangeredPlayer, Piece* endangeredKing, Board& board);
}; 

