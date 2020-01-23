#include "Pawn.h"

void Pawn::diagonalTaking(const Position& position, Board& board)
{
	Piece* piece = board[position];
	int player = piece->getPlayer();
	for (int(horSign) = 0; horSign < 2; horSign++)
	{
		Position dest(playerCorrespondingCremention(position[0], 1), crementByFuncs[horSign](position[1], 1));
		
		if (board.on(dest) && board[dest] != nullptr && board.isOpponent(board[position], board[dest]))
			board[position]->append2PossibleMoves(dest);
	}
}

void Pawn::doubleStride(const Position& position, Board& board)
{
	/* returns true if !draws to not check twice for single field advancement */

	Position probingPosition(position);
	for (int(i) = 0; i < 2; i++)
	{
		probingPosition[0] = playerCorrespondingCremention(probingPosition[0], 1);
		if (board[probingPosition] != nullptr)
			return;

		board[position]->append2PossibleMoves(probingPosition);
	}
}

void Pawn::advance(const Position& position, Board& board)
{
	Position newPos(playerCorrespondingCremention(position[0], 1), position[1]);
	if (!board[newPos] && board.on(position))
		board[position]->append2PossibleMoves(newPos);
}

void Pawn::probe(const Position& position, Board& board)
{
	this->playerCorrespondingCremention = crementByFuncs[board[position]->getPlayer()];

	diagonalTaking(position, board);

	if(!board[position]->draws)
		doubleStride(position, board);
	else
		advance(position, board);
}