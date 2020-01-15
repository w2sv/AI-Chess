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

public:
	int whiteOnBlack;

	int black;
	int white;
private:
	void resizeWindow();
	void horizontalPadding(int nWhitespaces);

	void displayEdge();
	void displaySquare(const Position& position, const Board& board);
public:
	Window();

	void setColor(int color);
	void clear();
	void reset(int duration, const Board& board);

	void display(const Board& board);
};