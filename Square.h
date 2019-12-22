#pragma once
#include "pch.h"

#include <iostream>
#include <Windows.h>

#include "Piece.h"

class Square
{
private:
	HANDLE hConsole;
public:
	Piece* piece;

	Square();
	void display() const;
};

