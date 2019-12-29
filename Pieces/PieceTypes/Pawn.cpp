#include "Pawn.h"

void Pawn::diagonalTaking(const Position& position, Board& board)
{
	int player = board[position]->getPlayer();
	for (int(horSign) = 0; horSign < 2; horSign++)
	{
		Position dest(playerCorrespondingCremention(position[0], 1), crementByFuncs[horSign](position[1], 1));
		
		if (board.on(dest) && board[dest] != nullptr && board.isOpponent(board[position], board[dest]))
			board[position]->add2PossibleMoves(dest);
	}
}

bool Pawn::doubleStride(const Position& position, Board& board)
{
	/* returns true if !draws to not check twice for single field advancement */

	if (!board[position]->draws)
	{
		Position probingPosition = position;
		for (int(i) = 0; i < 2; i++)
		{
			probingPosition[0] = playerCorrespondingCremention(probingPosition[0], 1);
			if (board[probingPosition])
				return 1;
			board[position]->add2PossibleMoves(probingPosition);
		}
		return 1;
	}
	return 0;
}

void Pawn::advance(const Position& position, Board& board)
{
	Position newPos = position;
	if (board[newPos] && board.on(position))
		board[position]->add2PossibleMoves(newPos);
}

void Pawn::probe(const Position& position, Board& board)
{
	this->playerCorrespondingCremention = crementByFuncs[board[position]->getPlayer()];

	diagonalTaking(position, board);

	bool advanceProbed = doubleStride(position, board);

	if (!advanceProbed)
		advance(position, board);

}