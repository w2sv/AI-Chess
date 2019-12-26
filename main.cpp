#include "pch.h"
#include <iostream>

#include "Window.h"
#include "Board.h"
#include "MoveGetter.h"
#include "Pieces/Piece.h"

int main()
{
	Window window;
	Board board;

	Position testingPosition = Position(5, 5);
	MoveGetter::getMoves(testingPosition, board);

	board.display();

	board[testingPosition]->printMoveVec();

	/*while (true)
	{
		board.display();
	}*/
}
