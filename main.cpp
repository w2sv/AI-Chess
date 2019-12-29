#include "pch.h"
#include <iostream>

#include "Window.h"
#include "Board.h"
#include "MoveGetter.h"
#include "Pieces/Piece.h"
#include "Game.h"
#include "Position.h"

int main()
{
	Window window;
	Board board;
	Game chess(board);
	board.display();

	while (true)
	{
		chess.play();
	}
}
