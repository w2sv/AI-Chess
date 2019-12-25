#include "Pawn.h"

Pawn::Pawn(const Position& position, Piece* piece, const Board& board)
	: position(position),
	  board(board),
	  piece(piece)
{
	this->playerCorrespondingCremention = crementByFuncs[piece->getPlayer()];
}

void Pawn::diagonalTaking(const Board& board)
{
	for (int(horSign) = 0; horSign < 2; horSign++)
	{
		Position dest(playerCorrespondingCremention(this->position[0], 1), crementByFuncs[horSign](this->position[1], 1));

		if (board.on(dest) && board.isOpponent(dest, this->piece->getPlayer()))
			piece->add2PossibleMoves(dest);
	}
}

bool Pawn::doubleStride(const Board& board)
{
	/* returns true if !draws to not check twice for single field advancement */

	if (!this->piece->draws)
	{
		Position probingPosition = this->position;
		for (int(i) = 0; i < 2; i++)
		{
			probingPosition[0] = playerCorrespondingCremention(probingPosition[0], 1);
			if (board[probingPosition].piece != nullptr)
				return 1;
			piece->add2PossibleMoves(probingPosition);
		}
		return 1;
	}
	return 0;
}

void Pawn::advance(const Board& board)
{
	Position newPos = position;
	if (board[newPos].piece != nullptr && board.on(position))
		piece->add2PossibleMoves(newPos);
}

void Pawn::probe()
{
	diagonalTaking(board);
	bool advanceProbed = doubleStride(board);
	if (!advanceProbed)
		advance(board);
}