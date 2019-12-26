#include "pch.h"
#include <iostream>

#include "Window.h"
#include "Board.h"
#include "MoveGetter.h"

int main()
{
	Window window;
	Board board;

	board.display();
	MoveGetter getter(board, Position(3, 3));
	getter.getMoves();

	board[Position(3,3)].piece->printMoveVec();

	/*while (true)
	{
		board.display();
	}*/
}
