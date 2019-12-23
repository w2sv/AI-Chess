#include "pch.h"
#include "Board.h"

Board::Board()
{
	this->hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	setBoard();
}
void Board::setBoard()
{
	
	// creating Pieces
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
	int j = -1;
	int i;
	for (size_t(vec_it); vec_it < 32; vec_it++)
	{
		// increment if not (j+1) % 16 == 0, else jump back to 0; 16 due to opposing pieces being placed consecutively in vec
		j = (j + 1) % 16 == 0 ? 0 : j + 1;
		
		// jump back and forth between row 0 and 7 if vec_it < 16, else between 1 and 6
		i = vec_it < 16 ? (vec_it % 2 == 0 ? 0 : 7) : (vec_it % 2 == 0 ? 1 : 6);
		
		// provide every piece with starting position, assign pieces to corespndingly apt position
		Position position = { j / 2, i };
		pieces[vec_it]->position = position;
		(*this)[position].piece = pieces[vec_it];
	}
}
Board& Board::operator=(const Board& object)
{
	return *this;
}
Square& Board::operator[](Position position)
{
	return this->board[position.first][position.second];
}
Square Board::operator[](Position position) const
{
	return this->board[position.first][position.second];
}
// ------------------
void Board::movePiece(Position oldPos, Position newPos)
{
	(*this)[newPos].piece = (*this)[oldPos].piece;
	(*this)[oldPos].piece = nullptr;
	(*this)[newPos].piece->draws += 1;
	(*this)[newPos].piece->position = newPos;
}

bool Board::isOpponent(const Position& dest, const int& player) const
{
	// static_assert((*this)[dest].piece != nullptr, "no piece located at destination");
	return (*this)[dest].piece->getPlayer() != player;
}
bool Board::isValidDestination(const Position& dest, const int& player) const
{
	return (*this)[dest].piece == nullptr ? 1 : isOpponent(dest, player);
}

void Board::display() const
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

	for (int(i) = 0; i < 8; i++)
	{
		std::cout << std::endl << std::endl << std::endl;
		for (int(j) = 0; j < 8; j++)
		{
			if (j == 0)   // print line number at beginning of each line
			{
				SetConsoleTextAttribute(hConsole, 65);
				std::cout << i + 1 << " ";
				SetConsoleTextAttribute(hConsole, 15);

				board[i][j].display();
			}
			else    // just display square
			{
				board[i][j].display();
			}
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
	std::cout << "    ";
	for (int(i) = 0; i < 8; i++)
	{
		if (i < 7)
		{
			SetConsoleTextAttribute(hConsole, 92); // -> white
			std::cout << char(65 + i) << "       "; // column characters
		}
		if (i == 7)
			std::cout << char(65 + i) << "    ";
	}
	SetConsoleTextAttribute(hConsole, 15);   // return to white once again
	std::cout << std::endl;
}