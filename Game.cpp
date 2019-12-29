#include "Game.h"

Game::Game(Board& board)
	: board(board),
	  currentPlayer(0)
{
	this->window = Window();
	this->input = new Input(window, board);

	initMoveVecs();
	displayMoveVecs();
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
/* */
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
				piece->printMoveVec();
		}
	}
}
/* */
void Game::switchPlayer()
{
	this->currentPlayer = -1 * this->currentPlayer + 1;
}
void Game::reset(const std::string& message)
{
	std::cout << message << std::endl;
	window.reset(3000, board);
	return play();
}
void Game::play()
{
	Draw move = input->getMove(currentPlayer);

	// check if draw valid
	if (!board[move[0]]->inPosVec(move[1]))
		reset("Invalid move");

	board.movePiece(move);

	MoveGetter::getMoves(move[1], board);

	switchPlayer();

	window.reset(0, board);
}