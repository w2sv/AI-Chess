#include <iostream>

#include "Board.h"
#include "MoveGetter.h"
#include "Pieces/Piece.h"
#include "Game.h"
#include "Position.h"


int main()
{
	Window window;
	std::cout << "FOO" << std::endl;

	Board board;

	window.display(board);

	Game chess(board, window);

	while (true)
	{
		chess.play();
	}
}
