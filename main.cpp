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

	board.display();

	Position testingPosition = Position(1, 1);
	MoveGetter::getMoves(testingPosition, board);

	board.print();

	std::cout << testingPosition << std::endl;
	board[testingPosition]->printMoveVec();

	/*while (true)
	{
		board.display();
	}*/
}
