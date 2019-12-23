#include "King.h"
#include "../../Board.h"

King::King(const bool& player)
	: Piece("King", player, 1000) {}

void King::getMoves(const Board& board)
{
	for (int(i) = -1; i < 2; i++)
	{
		for (int(j) = -1; j < 2; j++)
		{
			Position dest(this->position.first + i, this->position.second + j);
			if (board.isValidDestination(dest, this->player))
				add2MoveVec(dest);
		}
	}
}