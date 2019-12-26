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

	Position position = Position(3, 3);
	MoveGetter::getMoves(board, position);

	board[Position(3,3)].piece->printMoveVec();

	/*while (true)
	{
		board.display();
	}*/
}
