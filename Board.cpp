#include "Board.h"

Board::Board()
	: hConsole(GetStdHandle(STD_OUTPUT_HANDLE))
{
	std::cout << "called board constructor" << std::endl;
	setBoard();
}
void Board::setBoard()
{	
	this->board[0][0].piece = new Piece(0, "Rook");
	this->board[0][1].piece = new Piece(0, "Knight");
	this->board[0][2].piece = new Piece(0, "Bishop");
	this->board[0][3].piece = new Piece(0, "Queen");
	this->board[0][4].piece = new Piece(0, "King");
	
	this->board[3][3].piece = new Piece(0, "Bishop");
	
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
Board& Board::operator=(const Board& object)
{
	return *this;
}
Square& Board::operator[](Position position)
{
	return this->board[position[0]][position[1]];
}
Square Board::operator[](Position position) const
{
	return this->board[position[0]][position[1]];
}
// ------------------
void Board::movePiece(Position oldPos, Position newPos)
{
	(*this)[newPos].piece = (*this)[oldPos].piece;
	(*this)[oldPos].piece = nullptr;
	(*this)[newPos].piece->draws += 1;
}

// BOUND CHECK
bool Board::on(const int& i, const int& j) const
{
	return i < 8 && i >= 0 && j < 8 && j >= 0;
}

bool Board::on(const Position& position) const
{
	return position[0] < 8 && position[0] >= 0 && position[1] < 8 && position[1] >= 0;
}
int Board::getPositionPiecePlayer(const Position& position) const
{
	return (*this)[position].piece->getPlayer();
}
bool Board::isOpponent(const int& player, const Piece* targetPiece) const
{
	return targetPiece->getPlayer() != player;
}
bool Board::isValidDestination(const Position& dest, const int& player) const
{ 
	/* conducts bound check, returns true if dest nullptr || enemy piece */

	if (!on(dest))
		return 0;

	return (*this)[dest].piece == nullptr ? 1 : isOpponent(player, (*this)[dest].piece);
}

// DISPLAY
void Board::displayEdge() const
{
	std::cout << "    ";
	for (int(i) = 0; i < 8; i++)
	{
		if (i < 7)
		{
			SetConsoleTextAttribute(hConsole, 92); // tripping it up
			std::cout << char(65 + i) << "       "; // column characters
		}
		if (i == 7)
			std::cout << char(65 + i) << "    ";
	}
	SetConsoleTextAttribute(hConsole, 15);
}
void Board::display() const
{

	displayEdge();

	for (int(i) = 0; i < 8; i++)
	{
		std::cout << std::endl << std::endl;
		for (int(j) = 0; j < 8; j++)
		{
			if (j == 0)   // print line number at beginning of each line
			{
				SetConsoleTextAttribute(hConsole, 65);
				std::cout << i + 1 << " ";
				SetConsoleTextAttribute(hConsole, 15);
			}
			board[i][j].display();
			if (j == 7)
			{
				SetConsoleTextAttribute(hConsole, 15);
				std::cout << "|";
				SetConsoleTextAttribute(hConsole, 65);
				std::cout << i + 1 << " ";
				SetConsoleTextAttribute(hConsole, 15);
			}	
		}
		std::cout << std::endl << "  ";
		for (int(delimiter) = 0; delimiter < 62; delimiter++)
		{
			SetConsoleTextAttribute(hConsole, 15);
			std::cout << "_";
		}
	}
	std::cout << std::endl << std::endl;

	displayEdge();
	std::cout << std::endl;
}

void Board::print() const
{
	for (int(i) = 0; i < 8; i++)
	{
		for (int(j) = 0; j < 8; j++)
		{
			if (this->board[i][j].piece != nullptr)
				std::cout << i << " " << j << ": " << board[i][j].piece->getName() << std::endl;
			else
				std::cout << i << " " << j << ": " << "nullptr" << std::endl;
		}
	}
}