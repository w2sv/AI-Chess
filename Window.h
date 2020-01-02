#pragma once
#include <iostream>
#include <string>
#include <windows.h>

#include "Board.h"
#include "Pieces/Piece.h"

class Window
{
private:
	HANDLE console;

	void resizeWindow();
	void horizontalPadding(int nWhitespaces);

	void displayEdge();
	void displaySquare(const Position& position, const Board& board);

public:
	int whiteOnBlack;

	int black;
	int white;

	void setColor(int color);

	Window();
	void clear();
	void reset(int duration, const Board& board);

	void display(const Board& board);
};