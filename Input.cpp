#include "Input.h"

std::string Input::playerColors[2] = {"Blue", "Red"};

Draw Input::reset(const std::string& errorMessage, int displayDuration, const bool& currentPlayer, const Board& board, Window& window)
{
	std::cout << errorMessage << std::endl;
	window.reset(displayDuration, board);
	
	return Input::getMove(currentPlayer, board, window);
}

Draw Input::getMove(const bool& currentPlayer, const Board& board, Window& window)
{
	window.setColor(window.black + currentPlayer);
	std::cout << std::endl << Input::playerColors[currentPlayer];
	
	window.setColor(window.whiteOnBlack);

	std::cout << "'s turn" << std::endl;
	std::cout << "Enter move: " << std::endl;

	std::vector<Position> moveBuffer;
	for (size_t(i) = 0; i < 2; i++)
	{
		std::string inputBuffer;
		std::cout << ">";
		std::cin >> inputBuffer;

		if (inputBuffer == "exit")
		{
			std::cout << "terminated game" << std::endl;
			std::exit(0);
		}

		if (inputBuffer.size() != 2)
			return reset("Invalid input", 1500, currentPlayer, board, window);

		Position position(inputBuffer);

		if (!Board::on(position))
			return reset("Entered position beyond board bounds", 2000, currentPlayer, board, window);

		if (i == 0)
		{
			// checking whether piece at starting position, piece pertains to current player
			int ownPieceEval = board.isOwnPiece(currentPlayer, position);
			if (ownPieceEval == 0)
				return reset("There is no piece at the starting position", 3000, currentPlayer, board, window);
			if (ownPieceEval == 1)
				return reset("You're attempting to move your enemy's piece", 3000, currentPlayer, board, window);
		}

		if (i == 1)
		{
			// checking whether attempting to beat own piece
			if (board[position] != nullptr && board[position]->getPlayer() == currentPlayer)
				return reset("You're trying to beat your own piece", 3000, currentPlayer, board, window);
		}
		
		moveBuffer.push_back(position);
	}
	if (moveBuffer[0] == moveBuffer[1])
		return reset("You didn't move your piece", 2000, currentPlayer, board, window);

	Draw move(moveBuffer[0], moveBuffer[1]);

	return move;
}