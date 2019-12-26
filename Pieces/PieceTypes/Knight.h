#pragma once
#include <utility>
#include "../Piece.h"
#include "../../Position.h"
#include "../../Utils.h"
#include "../../Board.h"


class Knight
{
public:
	static void probe(const Position& position, Board& board);
};