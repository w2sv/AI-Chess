#include "Knight.h"

using namespace Utils;

void Knight::probe(const Position& position, Board& board)
{
	Piece* piece = board[position];
	for (int(longstep) = 1; longstep < 3; longstep++)
	{
		for (int(horsign) = 0; horsign < 2; horsign++)
		{
			crementByFunc horizontal_direction = crementByFuncs[horsign];
			for (int(vertsign) = 0; vertsign < 2; vertsign++)
			{
				crementByFunc vertical_direction = crementByFuncs[vertsign];
				
				Position dest(vertical_direction(position[0], longstep), horizontal_direction(position[1], -1 * longstep + 3)); // == 1 if longstep == 2 else 1
				
				if (board.isValidDestination(dest, piece->getPlayer()))
					piece->append2PossibleMoves(dest);
			}
		}
	}
}