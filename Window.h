#pragma once
#include <iostream>

#include <windows.h>

#include "Board.h"


class Window
{
public:
	Window();
	void clear();
	void reset(int duration, const Board& board);
};