#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <Windows.h>

#include "Board.h"
#include "Position.h"
#include "Draw.h"

#include "Window.h"

class Input
{
private:
	static Draw reset(const std::string& errorMessage, int displayDuration, const bool& currentPlayer, const Board& board, Window& window);
public:
	static std::string playerColors[2];
	static Draw getMove(const bool& currentPlayer, const Board& board, Window& window);
};