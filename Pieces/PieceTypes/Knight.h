#pragma once
#include "../Piece.h"
#include "../../Utils.h"
#include "../../Board.h"

using namespace Utils;

class Knight : public Piece
{
public:
	Knight(const bool& player)
		: Piece("Night", player, 5) {}
	
	void getMoves(const Board& board)
	{
		for (int(longstep) = 1; longstep < 3; longstep++)
		{
			for (int(horsign) = 1; horsign < 3; horsign++)
			{
				crementByFunc horizontal_direction = crementByFuncs[horsign];
				for (int(vertsign) = 1; vertsign < 3; vertsign++)
				{
					crementByFunc vertical_direction = crementByFuncs[vertsign];
					Position dest = std::make_pair(vertical_direction(this->position.first, longstep), horizontal_direction(this->position.second, -1 * longstep + 3));
					if (board.isValidDestination(dest, this->player))
						add2MoveVec(dest);
				}
			}
		}
	}
};