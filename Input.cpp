#include "Input.h"

std::string Input::playerColors[2] = { "Red", "Blue" };

Draw Input::reset(const std::string& errorMessage, const bool& currentPlayer, const Board& board, Window& window)
{
	std::cout << errorMessage << std::endl;
	window.reset(3000, board);
	return getMove(currentPlayer, board, window);
}

Draw Input::getMove(const bool& currentPlayer, const Board& board, Window& window)
{
	std::cout << Input::playerColors[currentPlayer] << "'s turn" << std::endl;
	std::cout << "enter move: " << std::endl;

	std::vector<Position> moveBuffer;
	for (size_t(i) = 0; i < 2; i++)
	{
		std::string* inputBuffer = new std::string;
		std::cin >> *inputBuffer;

		if (inputBuffer->size() != 2)
			reset("Invalid input", currentPlayer, board, window);

		Position position(*inputBuffer);

		if (!Board::on(position))
			reset("Entered position beyond board bounds", currentPlayer, board, window);

		if (i == 0)
		{
			// checking whether piece at starting position, piece pertains to current player
			int ownPieceEval = board.isOwnPiece(currentPlayer, position);
			if (ownPieceEval == 0)
				reset("There is no piece at the starting position", currentPlayer, board, window);
			if (ownPieceEval == 1)
				reset("You're attempting to move your enemy's piece", currentPlayer, board, window);
		}

		if (i == 1)
		{
			// checking whether attempting to beat own piece
			if (board[position] != nullptr && board[position]->getPlayer() == currentPlayer)
				reset("You're trying to beat your own piece", currentPlayer, board, window);
		}
		moveBuffer.push_back(position);
	}
	Draw move(moveBuffer[0], moveBuffer[1]);

	return move;
}