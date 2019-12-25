#pragma once
#include "../MoverTypes.h"
#include "../Piece.h"
#include "../../Position.h"
#include "../../Board.h"


class Bishop : public DiagonalMover
{
public:
	void probe(const Position& piecePosition, Piece* piece, const Board& board);
};