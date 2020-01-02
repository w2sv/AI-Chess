#pragma once
#include <utility>

#include "../Piece.h"
#include "../../Position.h"
#include "../../Utils.h"
#include "../../Board.h"
#include "../../Check.h"
#include "../../Draw.h"

class King
{
private:
	static void castle(const Position& position, Piece*& king, Board& board);
public:
	static void probe(const Position& position, Board& board);
};