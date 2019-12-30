#include "Game.h"

Game::Game(Board& board)
	: board(board),
	  currentPlayer(0), 
	  checkBool(0)
{
	window = Window();

	// initMoveVecs();
}
void Game::initMoveVecs()
{
	PieceMap::iterator it;
	for (int(player) = 0; player < 2; player++)
	{
		for (it = this->board.pieceMaps[player].begin(); it != this->board.pieceMaps[player].end(); it++)
			MoveGetter::getMoves(it->second, board);
	}
}
void Game::reset(const std::string& message, const Board& board)
{
	std::cout << message << std::endl;
	window.reset(3000, board);
	return play();
}
void Game::play()
{
	std::cout << "check bool: " << this->checkBool << std::endl;
	Draw move = Input::getMove(currentPlayer, board, window);

	// get move piece move vec
	MoveGetter::getMoves(move[0], board);
	
	// check if move valid 
	if (!board[move[0]]->inPosVec(move[1]))
		reset("Invalid move", board);

	// check if check resolved if offered
	if (this->checkBool)
	{
		Board boardCopy(this->board);
		boardCopy.movePiece(move);

		bool persistingCheck = Check::checkOffered(Utils::otherPlayer(this->currentPlayer), boardCopy);
		
		if (persistingCheck)
			reset("Persisting check", board);

		else
			this->checkBool = 0;
	}

	// execute move
	board.movePiece(move);

	// conduct check check
	this->checkBool = Check::checkOffered(currentPlayer, board);

	// switch player
	this->currentPlayer = Utils::otherPlayer(this->currentPlayer);

	window.reset(0, board);
}
// ------------------------>
/* WIP */
void Game::displayPieceMaps()
{
	PieceMap::iterator it;
	for (int(i) = 0; i < 2; i++)
	{
		for (it = this->board.pieceMaps[i].begin(); it != this->board.pieceMaps[i].end(); it++)
			std::cout << it->first->getName() << " " << it->second << std::endl;
	}
}
void Game::displayMoveVecs()
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			Piece* piece = this->board[Position(i, j)];
			if (piece != nullptr)
			{
				std::cout << Position(i, j) << ": ";
				piece->printMoveVec();
			}
		}
	}
}