#include "Board.h"
#include <windows.h>

Board::Board()
{
	setBoard();
	setPieceMaps();
}
Board::Board(const Board& original)
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			Position currentPosition(i, j);

			if (original[currentPosition] != nullptr)
			{
				Piece* copy = new Piece(*original[currentPosition]);
				(*this)[currentPosition] = copy;
			}
			else
				(*this)[currentPosition] = nullptr;
		}
	}
	setPieceMaps();
}
Board::~Board()
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			delete this->board[i][j].piece;
			this->board[i][j].piece = nullptr;
		}
	}
}
void Board::setBoard()
{	
	this->board[0][0].piece = new Piece(0, "Rook");
	this->board[0][1].piece = new Piece(0, "Knight");
	this->board[0][2].piece = new Piece(0, "Bishop");
	this->board[0][3].piece = new Piece(0, "Queen");
	this->board[0][4].piece = new Piece(0, "King");
	this->board[0][5].piece = new Piece(0, "Bishop");
	this->board[0][6].piece = new Piece(0, "Knight");
	this->board[0][7].piece = new Piece(0, "Rook");

	this->board[1][0].piece = new Piece(0, "Pawn");
	this->board[1][1].piece = new Piece(0, "Pawn");
	this->board[1][2].piece = new Piece(0, "Pawn");
	this->board[1][3].piece = new Piece(0, "Pawn");
	this->board[1][4].piece = new Piece(0, "Pawn");
	this->board[1][5].piece = new Piece(0, "Pawn");
	this->board[1][6].piece = new Piece(0, "Pawn");
	this->board[1][7].piece = new Piece(0, "Pawn");

	this->board[7][0].piece = new Piece(1, "Rook");
	this->board[7][1].piece = new Piece(1, "Knight");
	this->board[7][2].piece = new Piece(1, "Bishop");
	this->board[7][3].piece = new Piece(1, "Queen");
	this->board[7][4].piece = new Piece(1, "King");
	this->board[7][5].piece = new Piece(1, "Bishop");
	this->board[7][6].piece = new Piece(1, "Knight");
	this->board[7][7].piece = new Piece(1, "Rook");

	this->board[6][0].piece = new Piece(1, "Pawn");
	this->board[6][1].piece = new Piece(1, "Pawn");
	this->board[6][2].piece = new Piece(1, "Pawn");
	this->board[6][3].piece = new Piece(1, "Pawn");
	this->board[6][4].piece = new Piece(1, "Pawn");
	this->board[6][5].piece = new Piece(1, "Pawn");
	this->board[6][6].piece = new Piece(1, "Pawn");
	this->board[6][7].piece = new Piece(1, "Pawn");
}
void Board::setPieceMaps()
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			Position pos(i, j); Piece* piece = (*this)[pos];

			if (piece)
			{
				int player = piece->getPlayer();
				
				// add to player corresponding piece map
				pieceMaps[player].insert(PieceMapElement(piece, pos));

				// add pointer to pieceMap element to respective mover/nonMover Ptr Vecs
				/*MapElementPtr elementPtr;
				for (elementPtr = pieceMaps[player].begin(); elementPtr != pieceMaps[player].end(); elementPtr++)
				{
					if (elementPtr->first == piece)
					{
						piece->isMover == 1 ? movers[player].push_back(elementPtr) : nonMovers[player].push_back(elementPtr);
						break;
					}	
				}*/
			}
		}
	}
	/*for (int(i) = 0; i < 2; i++)
	{
		for (const auto& el : movers[i])
			std::cout << el->first->getName() << std::endl;
	
		for (const auto& el : nonMovers[i])
			std::cout << el->first->getName() << std::endl;
	}*/
}
Piece* Board::retrievePiece(const bool& player, const char& abbreviation, int nTh) const
{
	PieceMap::const_iterator mapIt;
	
	int instanceCounter(0);
	for (mapIt = this->
		pieceMaps[player].cbegin(); mapIt != this->pieceMaps[player].cend(); mapIt++)
	{
		if (mapIt->first->getAbbreviation() == abbreviation)
		{
			if (instanceCounter == nTh)
				return mapIt->first;

			instanceCounter++;
		}
	}
	return nullptr;
}
// OVERLOADS
Piece* Board::operator[](const Position& position) const
{
	return this->board[position[0]][position[1]].piece;
}
Piece*& Board::operator[](const Position& position)
{
	return this->board[position[0]][position[1]].piece;
}
// ------------------
/* execute move, delete piece at target position if applicable, 
   update piece map entries accordingly 
*/
void Board::executeMove(const Draw& draw)
{
	Piece* piece = (*this)[draw[0]];
	int player = piece->getPlayer();

	/*piece->printBlockedPiecesVec(0);
	piece->printBlockedPiecesVec(1);*/
	
	// update moving piece position in piece map	
	this->pieceMaps[player][piece] = draw[1]; 

	// remove piece located at target position if one present
	Piece* enemyPiece = (*this)[draw[1]];
	
	if (enemyPiece != nullptr)
	{
		this->pieceMaps[Utils::otherPlayer(player)].erase(enemyPiece);
		delete enemyPiece; enemyPiece = nullptr;
	}

	// execute move
	(*this)[draw[1]] = piece;
	(*this)[draw[0]] = nullptr;
	(*this)[draw[1]]->draws += 1;
}
void Board::executeMove(const Position& start, const Position& end)
{
	executeMove(Draw(start, end));
}
// BOUND CHECK
bool Board::on(const Position& position)
{
	return position[0] < 8 && position[0] >= 0 && position[1] < 8 && position[1] >= 0;
}
bool Board::isOpponent(const bool& player, const Piece* targetPiece) const
{
	return targetPiece->getPlayer() != player;
}
bool Board::isOpponent(const Piece* ownPiece, const Piece* targetPiece) const
{
	return ownPiece->getPlayer() != targetPiece->getPlayer();
}
bool Board::isValidDestination(const Position& dest, const int& player) const
{ 
	/* conducts bound check, returns true if dest nullptr || enemy piece */

	if (!on(dest))
		return 0;

	return (*this)[dest] == nullptr ? 1 : isOpponent(player, (*this)[dest]);
}

// DRAW VALIDITY
int Board::isOwnPiece(const bool& player, const Position& position) const
{
	if ((*this)[position] == nullptr)
		return 0;
	
	else if ((*this)[position]->getPlayer() != player)
		return 1;
	
	else 
		return 2;
}
// WIP
void Board::printMoveVecs() const
{
	std::cout << "MOVE VECS: " << std::endl;
	PieceMap::const_iterator it;
	for (int(player) = 0; player < 2; player++)
	{
		for (it = pieceMaps[player].begin(); it != pieceMaps[player].end(); it++)
		{
			std::cout << it->first->possibleMoves->size() << std::endl;
			PositionVec* positionVec = it->first->possibleMoves;
			if (positionVec->size())
			{
				std::cout << it->first->getName() << " at " << it->second << ": ";

				PositionVec::const_iterator positionIt;
				for (positionIt = positionVec->begin(); positionIt != positionVec->end(); positionIt++)
					std::cout << *positionIt << ", ";
				std::cout << std::endl;
			}
		}
	}
}
void Board::printBlockingPieces(const int& player) const
{
	std::cout << "blocked movers: " << std::endl;

	PieceMap::const_iterator it;
	for (it = pieceMaps[player].cbegin(); it != pieceMaps[player].cend(); it++)
	{
		if (it->first->ownBlockedMovers->size())
		{
			std::cout << it->first->getName() << " " << it->second << ": " << std::endl;
			for (const auto& el : *it->first->ownBlockedMovers)
				std::cout << el << ", ";
			std::cout << std::endl;
		}
	}
}
void Board::print() const
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			Position curr(i, j);
			if ((*this)[curr])
				std::cout << curr << ": " << (*this)[curr]->getName() << ";";
		}
	}
	std::cout << std::endl;
}