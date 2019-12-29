#pragma once
#include "Board.h"
#include "Utils.h"
#include "Position.h"
#include "MoveGetter.h"

#include "MoveVecComputation.h"

class Check
{
public:
	static bool checkOffered(const bool& offeringPlayer, Board& board);
};

