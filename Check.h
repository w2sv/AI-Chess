#pragma once
#include "Board.h"
#include "Utils.h"
#include "Position.h"
#include "MoveGetter.h"

#include "move_getting.h"

class Check
{
public:
	static bool checkOffered(const bool& offeringPlayer, Board& board);
};

