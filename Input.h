#pragma once
#include <iostream>
#include <vector>

#include "Board.h"
#include "Position.h"
#include "Draw.h"

#include "Window.h"

class Input
{
private:
	static std::string playerColors[2];
	static Draw reset(const std::string& errorMessage, const bool& currentPlayer, const Board& board, Window& window);
public:
	static Draw getMove(const bool& currentPlayer, const Board& board, Window& window);
};

