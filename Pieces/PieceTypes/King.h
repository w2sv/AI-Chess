#pragma once
#include <utility>

#include "../Piece.h"


class King : public Piece
{
public:
	King(int& player, Position position)
		: Piece("King", player, 1000, position) {}
	
	void getMoves(const Board& board)
	{
		for (int(i) = -1; i < 2; i++)
		{
			for (int(j) = -1; j < 2; j++)
			{
				Position dest = std::make_pair( this->position.first + i, this->position.second + j );
				if (board.isValidDestination(dest, this->player))
					add2MoveVec(dest);
			}
		}
	}
};
