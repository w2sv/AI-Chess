#include "Game.h"

Game::Game(Board& board, const Window& window)
	: currentPlayer(0), 
	  checkBool(0),
	  board(board),
	  window(window)
{
	for (int(player) = 0; player < 2; player++)
		retrieveKing(player);

	initBlockingPieces();
}
// --------------------->
/* INITIALIZATION */
void Game::initBlockingPieces()
{
	PieceMap::iterator it;
	for (int(player) = 0; player < 2; player++)
	{
		for (it = this->board.pieceMaps[player].begin(); it != this->board.pieceMaps[player].end(); it++)
		{
			if(it->first->isMover)
				MoveGetter::getMoves(it->second, board);
		}	
	}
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
// ---------------------->
// PLAYING

void Game::reset(const std::string& message, const Board& board)
{
	std::cout << message << std::endl;
	window.reset(3000, board);
	return play();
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
void Game::pawnPromotion(const Position& position)
{
	std::cout << "What do you want to transform your pawn into?" << std::endl << "Enter name in uppercase: " << std::endl;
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
bool Game::isValidMove(const Draw& move)
{
	// get move piece move vec
	MoveGetter::getMoves(move[0], board);

	// check if move valid 
	return board[move[0]]->inPosVec(move[1]);	
}
int Game::ownCheck(const Draw& move)
{
	Board boardCopy(this->board);
	boardCopy.movePiece(move);
	Piece* copyKing = boardCopy.retrievePiece(this->currentPlayer, 'K');

	bool ownCheck = Check::checkOffered(Utils::otherPlayer(this->currentPlayer), copyKing, boardCopy);

	if (ownCheck)
	{
		if (this->checkBool)
			return 1;
		else    
			return 2;
	}
	else
		this->checkBool = 0;

	return 0;
}
void Game::specialMove(const Draw& move)
{
	// rook movement in case of castling initialized by king movement
	if (board[move[1]]->getAbbreviation() == 'K' && abs(move[0][1] - move[1][1]) == 2)
		rookMovementCastling(move);

	// pawn promotion? 
	if (board[move[1]]->getAbbreviation() == 'P' && move[1][0] == 0 || move[1][0] == 7)
		pawnPromotion(move[1]);
}
void Game::isCheckM8By(const int& opponent)
{
	if (Check::checkMate(opponent, kings[opponent], board))
	{
		std::cout << Input::playerColors[currentPlayer] << " wins!" << std::endl;
		Sleep(10000);
		std::exit(0);
	}
}
void Game::isDraw()
{
	const std::string drawPieces[2] = { "Bishop", "Knight" };
	if (board.pieceMaps[0].size() <= 2 && board.pieceMaps[1].size() <= 2)
	{
		PieceMap::const_iterator it;
		for (int(i) = 0; i < 2; i++)
		{
			bool drawPiece(false);
			PieceMap* pieceMap = &board.pieceMaps[i];
			for (it = pieceMap->cbegin(); it != pieceMap->cend(); it++)
			{
				if (std::find(drawPieces, drawPieces, it->first->getName()) != nullptr)
				{
					drawPiece = 1; break;
				}
			}
			if (pieceMap->size() > 1 && !drawPiece)
				return;
		}
		std::cout << "Draw" << std::endl;
		std::exit(0);
	}
}
void Game::updateBlockedPieces(const Draw& move, const PositionVec& previouslyBlockedPieces)
{
	Piece* movedPiece = board[move[1]];

	// delete existent blocked piece vector
	if (movedPiece->blockedPieces->size())
	{		
		delete movedPiece->blockedPieces; movedPiece->blockedPieces = nullptr;
		movedPiece->blockedPieces = new PositionVec;

		PositionVec::const_iterator it;
		for(it = previouslyBlockedPieces.cbegin(); it != previouslyBlockedPieces.cend(); it++)
			MoveGetter::getMoves(*it, board);
	}

	int player = movedPiece->getPlayer();
	PieceMap::iterator it;
	for (it = board.pieceMaps[player].begin(); it != board.pieceMaps[player].end(); it++)
	{
		if (it->first->isMover && !(it->second == move[1]) && std::find(previouslyBlockedPieces.begin(), previouslyBlockedPieces.end(), it->second) == previouslyBlockedPieces.end())
		{
			PositionVec* possibleMoves = it->first->possibleMoves;
			if (std::find(possibleMoves->begin(), possibleMoves->end(), move[1]) != possibleMoves->end())
				movedPiece->add2BlockedPieces(it->second);
		}
	}
}
void Game::switchPlayer()
{
	this->currentPlayer = Utils::otherPlayer(this->currentPlayer);
}
void Game::play()
{
	std::cout << "check bool: " << this->checkBool << std::endl;
	Draw move = Input::getMove(currentPlayer, board, window);
	
	// compute move vector, query if destination within
	if (!isValidMove(move))
		return reset("Invalid move", board);

	// reset if present check not resolved or move putting current player into check
	int ownCheckEval = ownCheck(move);
	
	if (ownCheckEval == 1)
		return reset("Didn't break check", board);
	
	else if (ownCheckEval == 2)
		return reset("You're putting yourself in check", board);

	board.movePiece(move);

	// castling or pawn promotion?
	specialMove(move);

	PositionVec previouslyBlockedPieces(*board[move[1]]->blockedPieces);
	updateBlockedPieces(move, previouslyBlockedPieces);
	
	// conduct check check
	int opponent = Utils::otherPlayer(currentPlayer);
	// this->checkBool = Check::checkOffered(currentPlayer, kings[opponent], board);
	
	Position endangeredKingPosition(board.pieceMaps[opponent][kings[opponent]]);
	this->checkBool = Check::checkOfferedSpecific(endangeredKingPosition, move[1], previouslyBlockedPieces, board);

	// if so, check if m8
	if (this->checkBool)
		isCheckM8By(opponent);

	switchPlayer();
	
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