#include "Game.h"

Game::Game(Board& board, const Window& window)
	: currentPlayer(0), 
	  checkBool(0),
	  board(board),
	  window(window)
{
	for (int(player) = 0; player < 2; player++)
		retrieveKing(player);

	// initMoveVecs();
	// board.printMoveVecs();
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
void Game::retrieveKing(const int& player)
{
	for (const auto& pieceIterator : board.pieceMaps[player])
	{
		if (pieceIterator.first->getAbbreviation() == 'K')
		{
			kings[player] = pieceIterator.first;
			return;
		}
	}
}
void Game::rookMovementCastling(const Draw& move)
{
	bool positiveDirectionKingMovement(move[1][1] > move[0][1]);
	int i = move[0][0];
	Position rookPosition(i, 7 * positiveDirectionKingMovement);
	
	int j = positiveDirectionKingMovement ? 5 : 3;
	Position rookDest(i, j);

	this->board.movePiece(Draw(rookPosition, rookDest));
}
// --------------->
void Game::reset(const std::string& message, const Board& board)
{
	std::cout << message << std::endl;
	window.reset(3000, board);
	return play();
}
void Game::play()
{
	Draw move = Input::getMove(currentPlayer, board, window);

	// get move piece move vec
	MoveGetter::getMoves(move[0], board);
	
	// check if move valid 
	if (!board[move[0]]->inPosVec(move[1]))
		return reset("Invalid move", board);

	// check if check resolved if previously offered
	if (this->checkBool)
	{
		Board boardCopy(this->board);
		boardCopy.movePiece(move);

		bool persistingCheck = Check::checkOffered(Utils::otherPlayer(this->currentPlayer), kings[this->currentPlayer], boardCopy);
		
		if (persistingCheck)
			reset("Persisting check", board);
		else
			this->checkBool = 0;
	}

	// execute move
	board.movePiece(move);

	// if castling initialized by king movement move rook accordingly
	if (board[move[1]]->getAbbreviation() == 'K' && abs(move[0][1] - move[1][1]) == 2)
		rookMovementCastling(move);

	if (board[move[1]]->getAbbreviation() == 'P' && move[1][0] == 0 || move[1][0] == 7)
		pawnPromotion(move[1]);

	// conduct check check
	int opponent = Utils::otherPlayer(currentPlayer);
	this->checkBool = Check::checkOffered(currentPlayer, kings[opponent], board);
	
	// if so check if m8
	if (this->checkBool)
	{
		if (Check::checkMate(opponent, kings[opponent], board))
		{
			std::cout << Input::playerColors[currentPlayer] << " wins!" << std::endl;
			Sleep(10000);
			std::exit(0);
		}
	}

	// switch player
	this->currentPlayer = Utils::otherPlayer(this->currentPlayer);

	window.reset(0, board);
}
void Game::pawnPromotion(const Position& position)
{
	std::cout << "What do you want to transform your pawn into?" << std::endl <<  "Enter name in uppercase: " << std::endl;
	std::string pieceType;
	std::cin >> pieceType;

	std::string validReplacementPieces[4] = { "Knight", "Bishop", "Rook", "Queen" };

	std::string* nameIt;
	nameIt = std::find(validReplacementPieces, validReplacementPieces + 4, pieceType);
	if (!nameIt)
	{
		std::cout << "Invalid piece name" << std::endl;
		Sleep(3000);
		return pawnPromotion(position);
	}

	int player = board[position]->getPlayer();
	this->board.pieceMaps[player].erase(board[position]);
	delete this->board[position];

	Piece* newPiece = new Piece(player, pieceType);
	this->board[position] = newPiece;
	this->board.pieceMaps[player].insert(PieceMapElement(newPiece, position));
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