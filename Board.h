#pragma once
#include <vector>
#include <iostream>
#include <stdlib.h>
#include <windows.h>

#include "Square.h"

class Board
{
private:
	Square board[8][8];
	HANDLE hConsole;
public:
	Board();
	void setBoard();
	void movePiece(int oldPos[2], int newPos[2]);

	Board& operator=(const Board& object);
	Square& operator[](int* ind_arr); // r-value overload for assignment
	Square operator[](int* ind_arr) const; // l-value overload for display

	void display() const;
};