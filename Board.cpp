#include "Board.h"

Board::Board()
{
	this->hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	setBoard();
}
void Board::setBoard()
{
	
	/*// creating Pieces
	pieces.reserve(32);
	
	// create backline pieces; opposing pieces being inserted consecutively into vector
	int pieceInc = 0;
	for (size_t(i) = 0; i < 8; i++)
	{
		for (int(player) = 0; player < 2; player++)
		{
			Piece* piece;
			switch (i)
			{
			case 0:
				piece = new Rook(player);
			case 1:
				piece = new Knight(player);
			case 2:
				piece = new Bishop(player);
			case 3:
				piece = new Queen(player);
			case 4:
				piece = new King(player);
			}
			pieces.push_back(piece);
		}
		// increment if i < 4; jump back to bishop after queens were created; else decrement
		i == 4 ? pieceInc -= 2 : (i < 5 ? pieceInc++ : pieceInc--);
	}
	// add pawns
	for (size_t(i) = 0; i < 8; i++)
	{
		for (int(player) = 0; player < 2; player++)
			pieces.push_back(new Pawn(player));
	}

	// place pieces on board
	int j = -1; int i;
	for (size_t(vec_it) = 0; vec_it < 32; vec_it++)
	{
		// increment if not (j+1) % 16 == 0, else jump back to 0; 16 due to opposing pieces being placed consecutively in vec
		j = (j + 1) % 16 == 0 ? 0 : j + 1;
		
		// jump back and forth between row 0 and 7 if vec_it < 16, else between 1 and 6
		i = vec_it < 16 ? (vec_it % 2 == 0 ? 0 : 7) : (vec_it % 2 == 0 ? 1 : 6);
		
		// provide every piece with starting position, assign pieces to corespndingly apt position
		Position position = { j / 2, i };
		pieces[vec_it]->position = position;
		(*this)[position].piece = pieces[vec_it];
	}*/
	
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

	/*this->board[6][6].piece->getMoves(*this);
	this->board[6][6].piece->printMoveVec();*/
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

bool Board::isOpponent(const Position& dest, const int& player) const
{
	assert((*this)[dest].piece != nullptr);
	return (*this)[dest].piece->getPlayer() != player;
}
bool Board::isValidDestination(const Position& dest, const int& player) const
{ 
	/* conducts bound check, returns true if dest nullptr || enemy piece */

	return on(dest) & (*this)[dest].piece == nullptr ? 1 : isOpponent(dest, player);
}

// BOUND CHECK
bool Board::on(const int& i, const int& j) const
{
	return i < 8 & i >= 0 & j < 8 & j >= 0;
}

bool Board::on(const Position& position) const
{
	return position[0] < 8 & position[0] >= 0 & position[1] < 8 & position[1] >= 0;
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
		}
	}
}