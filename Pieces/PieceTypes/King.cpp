#include "King.h"


void King::probe(const Position& position, Board& board)
{
	Piece* king = board[position];
	for (int(i) = -1; i < 2; i++)
	{
		for (int(j) = -1; j < 2; j++)
		{
			Position dest(position[0] + i, position[1] + j);
			if (board.isValidDestination(dest, king->getPlayer()))
				king->add2PossibleMoves(dest);
		}
	}
}