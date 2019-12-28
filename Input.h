#pragma once
#include <iostream>
#include <vector>

#include "Board.h" // on board checking, targeted piece pertaining to current player
#include "Position.h"
#include "Draw.h"

#include "Window.h"

/*Singleton */

class Input
{
private:
	
	Window window;
	Board board;

	Draw reset(const std::string& errorMessage, const bool& currentPlayer);
public:
	Input(const Window& window, const Board& board);
	// static Input& getInstance(const Window& window, const Board& board);

	Input(Input const&) = delete;
	void operator=(Input const&) = delete;

	Draw getMove(const bool& currentPlayer);
};

