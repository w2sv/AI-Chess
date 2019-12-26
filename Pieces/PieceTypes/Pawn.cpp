#include "Pawn.h"

Pawn::Pawn(const Position& position, Board& board)
	: position(position),
	  board(board)
{
	this->piece = board[position];
	this->playerCorrespondingCremention = crementByFuncs[piece->getPlayer()];
}

void Pawn::diagonalTaking()
{
	for (int(horSign) = 0; horSign < 2; horSign++)
	{
		Position dest(playerCorrespondingCremention(this->position[0], 1), crementByFuncs[horSign](this->position[1], 1));

		if (board.on(dest) && board[dest] && board.isOpponent(this->piece, board[dest]))
		{
			piece->add2PossibleMoves(dest);
			std::cout << "appended diagonal taking" << std::endl;
		}
	}
}

bool Pawn::doubleStride()
{
	/* returns true if !draws to not check twice for single field advancement */

	if (!this->piece->draws)
	{
		Position probingPosition = this->position;
		for (int(i) = 0; i < 2; i++)
		{
			probingPosition[0] = playerCorrespondingCremention(probingPosition[0], 1);
			if (board[probingPosition])
				return 1;
			piece->add2PossibleMoves(probingPosition);
			std::cout << "appended double stride" << std::endl;
		}
		return 1;
	}
	return 0;
}

void Pawn::advance()
{
	Position newPos = position;
	if (board[newPos] && board.on(position))
		piece->add2PossibleMoves(newPos);
}

void Pawn::probe()
{
	std::cout << "Foo1" << std::endl;
	diagonalTaking();
	std::cout << "Foo2" << std::endl;

	bool advanceProbed = doubleStride();
	std::cout << "Foo3" << std::endl;

	if (!advanceProbed)
		advance();
	std::cout << "Foo4" << std::endl;

}