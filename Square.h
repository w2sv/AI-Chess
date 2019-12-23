#pragma once
#include "pch.h"

#include <iostream>
#include <Windows.h>

#include "Pieces/Piece.h"

class Square
{
private:
	HANDLE hConsole;
public:
	Piece* piece;

	Square();
	void display() const;
	~Square();
};

