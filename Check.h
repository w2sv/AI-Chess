#pragma once
#include "Board.h"
#include "Utils.h"
#include "Position.h"
#include "MoveGetter.h"
#include "Window.h"
#include "Draw.h"
#include "Types.h"
#include "Pieces/Piece.h"

#include <iterator>

class Check
{
public:
	static bool checkOffered(const bool& offeringPlayer, Piece* endangeredKing, Board& board);
	static bool checkMate(const bool& endangeredPlayer, Piece* endangeredKing, Board& board);


	static Piece* checkOfferedSpecific(const Position& endangeredKingPos, const Position& newPos, PositionVec& endangeringPieces, Board& board);

	static bool introducesOwnCheck(const Position& endangeredKingPos, const Draw& move, Board& board);
	static bool introducesOwnCheckKingMovement(const bool& opponent, const Draw& move, Board& board);

	static DrawVector moverResolutions(const Position& endangeredKingPos, const Position& checkOfferingPiecePosition, Board& board);
	static DrawVector checkResolutions(const Position& endangeredKingPos, const Position& checkOfferingPiecePosition, Board& board);

	static bool pawnThreatened(const bool& threateningPlayer, const Position& pawnPos, const Position& targetPos);
	static bool possiblePawnMove(const Position& currentPos, const Position& target, const Board& board);
}; 

