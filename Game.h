#pragma once
#include "Board.h"
#include "MoveGetter.h"

class Game
{
private:
	Board board;
	int currentPlayer;
public:
	Game(Board& board);
};

