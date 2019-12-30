#include "pch.h"
#include <iostream>

#include "Window.h"
#include "Board.h"
#include "MoveGetter.h"
#include "Pieces/Piece.h"
#include "Game.h"
#include "Position.h"

// !
#include "Draw.h"

int main()
{
	Window window;
	Board board;

	board.display();

	Game chess(board);

	while (true)
	{
		chess.play();
	}
}
