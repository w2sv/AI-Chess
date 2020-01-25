#include "Game.h"

Game::Game(Board& board, const Window& window)
	: currentPlayer(0), 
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
	/// computes position vecs for all movers which inherently initializes blocking connections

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
/*void Game::initMoveVecs()
{
	PieceMap::iterator it;
	for (int(player) = 0; player < 2; player++)
	{
		for (it = this->board.pieceMaps[player].begin(); it != this->board.pieceMaps[player].end(); it++)
			MoveGetter::getMoves(it->second, board);
	}
}*/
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

	this->board.executeMove(Draw(rookPosition, rookDest));
}
void Game::specialMove(const Draw& move)
{
	// rook movement in case of castling initialized by king movement
	if (board[move[1]]->getName() == "King" && abs(move[0][1] - move[1][1]) == 2)
		rookMovementCastling(move);

	// pawn promotion? 
	if (board[move[1]]->getName() == "Pawn" && (move[1][0] == 0 || move[1][0] == 7))
		pawnPromotion(move[1]);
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

void Game::exitScreen()
{
	std::cout << Input::playerColors[this->currentPlayer] << " wins!" << std::endl;
	Sleep(10000);
	std::exit(0);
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
void Game::updateBlockedMovers(const Draw& move, bool ownOnes)
{
	/// 
	Position newPiecePos = move[1];
	Piece* movedPiece = board[newPiecePos];

	PositionVec copy(*movedPiece->blocked[ownOnes]);

	// iterate through previously blocked movers and update blocking caches;
	// remove old piece position from blocked caches
	if (copy.size())
	{
		// reset actual blocked pieces vector
		movedPiece->blocked[ownOnes]->clear();

		// compute new move vectors of previously blocked pieces, 
		// automatically appends pieces to blockedPiece vec of moved piece if appropriate
		PositionVec::const_iterator it;

		for (it = copy.cbegin(); it != copy.cend(); it++)
		{
			// remove old moving piece position from previously blocked movers
			Piece* previouslyBlockedMover = board[*it];

			previouslyBlockedMover->blockedBy.remove(ownOnes, move[0]);

			MoveGetter::getMoves(*it, board);
		}
	}

	// query pieces getting blocked by moved piece at its new position, 
	// assumes that corresponding move vecs up to current move up to date 
	int player = movedPiece->getPlayer();
	int queryPieces = ownOnes == 1 ? player : Utils::otherPlayer(player);

	PieceMap::iterator it;

	for (it = board.pieceMaps[queryPieces].begin(); it != board.pieceMaps[queryPieces].end(); it++)
	{
		// test for pieces which are movers, != currently moved piece, not in previouslyBlockedPieces vec since those already queried
		if (it->first->isMover && !(it->second == newPiecePos) && std::find(copy.begin(), copy.end(), it->second) == copy.end())
		{
			PositionVec* possibleMoves = it->first->possibleMoves;
			
			if (std::find(possibleMoves->begin(), possibleMoves->end(), newPiecePos) != possibleMoves->end())
				movedPiece->blocked[1]->push_back(it->second);
		}
	}
}
void Game::switchPlayer()
{
	this->currentPlayer = Utils::otherPlayer(this->currentPlayer);
}
void Game::play()
{
	Draw move = Input::getMove(currentPlayer, board, window);
	
	// compute move vector, query if destination within
	if (!isValidMove(move))
		return reset("Invalid move", board);
	
	if (checkResolutionMoves && checkResolutionMoves->size()) // ?
	{	
		// query if existent check successfully resolved
		bool isCheckResolution = std::find(this->checkResolutionMoves->begin(), this->checkResolutionMoves->end(), move) != this->checkResolutionMoves->end();
		
		if (!isCheckResolution)
			return reset("You didn't resolve existent check", board);

		else
		{
			delete this->checkResolutionMoves;
			this->checkResolutionMoves = nullptr;
		}
	}
	else
	{
		// check if move introduces own check
		Position ownKingPos(board.pieceMaps[currentPlayer][kings[currentPlayer]]);
		
		if (Check::introducesOwnCheck(ownKingPos, move, board))
			return reset("You're putting yourself into check", board);
	}
	
	board.executeMove(move);

	updateBlockedMovers(move, 0);

	// castling or pawn promotion?
	specialMove(move);

	// store formerly blocked own pieces for move specific check inquery
	PositionVec prevBlockedOwnMovers(*board[move[1]]->blocked[1]);

	updateBlockedMovers(move, 1); // BUG WHEN MOVING PIECE THAT BLOCKS MOVER
	
	// conduct check check
	int opponent = Utils::otherPlayer(currentPlayer);
	
	Position opponentKingPos(board.pieceMaps[opponent][kings[opponent]]);
	Piece* checkOfferingPiece = Check::checkOfferedSpecific(opponentKingPos, move[1], prevBlockedOwnMovers, board);

	if (checkOfferingPiece)
	{
		Position checkOfferingPiecePos(board.pieceMaps[currentPlayer][checkOfferingPiece]);

		DrawVector checkResolutions = Check::checkResolutions(opponentKingPos, checkOfferingPiecePos, board);
		this->checkResolutionMoves = new DrawVector(checkResolutions);

		if (!checkResolutions.size())
			exitScreen();

	}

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