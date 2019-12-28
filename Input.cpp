#include "Input.h"


Input::Input(const Window& window, const Board& board)
	: window(window),
	  board(board)
{}
Draw Input::reset(const std::string& errorMessage, const bool& currentPlayer)
{
	std::cout << errorMessage << std::endl;
	window.reset(3000, this->board);
	return getMove(currentPlayer);
}

Draw Input::getMove(const bool& currentPlayer)
{
	std::cout << "player " << currentPlayer << "'s turn" << std::endl;
	std::cout << "enter move: " << std::endl;

	std::vector<Position> moveBuffer;
	for (size_t(i) = 0; i < 2; i++)
	{
		std::string inputBuffer;
		std::cin >> inputBuffer;

		if (inputBuffer.size() != 2)
			reset("Invalid input", currentPlayer);

		Position position(inputBuffer);

		if (!Board::on(position))
			reset("Entered position beyond board bounds", currentPlayer);

		if (i == 0)
		{
			// checking whether piece at starting position, piece pertains to current player
			int ownPieceEval = this->board.isOwnPiece(currentPlayer, position);
			if (ownPieceEval == 0)
				reset("There is no piece at the starting position", currentPlayer);
			if (ownPieceEval == 1)
				reset("You're attempting to move your enemy's piece", currentPlayer);
		}

		if (i == 1)
		{
			// checking whether attempting to beat own piece
			if (board[position]->getPlayer() == currentPlayer)
				reset("You're trying to beat your own piece", currentPlayer);
		}
		

		moveBuffer.push_back(position);
	}
	Draw move(moveBuffer[0], moveBuffer[1]);
	
	return move;
}