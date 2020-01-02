#pragma once
#include <iostream>
#include <Windows.h>

#include "Pieces/Piece.h"

class Square
{
public:
	Piece* piece;

	Square();
	~Square();
};

