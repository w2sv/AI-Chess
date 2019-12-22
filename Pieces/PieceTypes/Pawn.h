#pragma once
#include <utility>
#include "../Piece.h"
#include "../../Utils.h"
#include "../../Board.h"

using namespace Utils;

class Pawn : public Piece
{
private:
	crementByFunc playerCorrespondingCremention;
public:
	Pawn(int& player, Position position)
		: Piece("Pawn", player, 1, position)
	{
		this->playerCorrespondingCremention = crementByFuncs[player];
	}

	void diagonalTaking(const Board& board)
	{
		for (int(horSign) = 0; horSign < 2; horSign++)
		{
			Position dest = { playerCorrespondingCremention(this->position.first, 1), crementByFuncs[horSign](this->position.second, 1) };
			
			if (board.isOpponent(dest, this->player))
				add2MoveVec(dest);
		}
	}

	bool doubleStride(const Board& board)
	{
		/* returns true if !draws to not check twice for single field advancement */

		if (!this->draws)
		{
			Position probingPosition = this->position;
			for (int(i) = 0; i < 2; i++)
			{
				probingPosition.first = playerCorrespondingCremention(probingPosition.first, 1);
				if (board[probingPosition].piece != nullptr)
					return 1;
				add2MoveVec(probingPosition);
			}
			return 1;
		}
		return 0;
	}

	void advance(const Board& board)
	{
		Position newPos = std::make_pair(playerCorrespondingCremention(this->position.first, 1), this->position.second);
		if (board[newPos].piece != nullptr)
			add2MoveVec(newPos);
	}

	void getMoves(const Board& board)
	{
		diagonalTaking(board);
		bool advanceProbed = doubleStride(board);
		if (!advanceProbed)
			advance(board);
	}
};