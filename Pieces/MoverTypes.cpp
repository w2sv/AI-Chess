#include "MoverTypes.h"

// TODO: figure out way to abort function repetition

using namespace Utils;

void StraightMover::iterate(Position& probingPosition, const int& cycle)
{
	crementFuncs[cycle / 2](probingPosition[cycle % 2]);
}

void StraightMover::probe(const Position& piecePosition, Board& board)
{
	Piece* piece = board[piecePosition].piece;
	int player = piece->getPlayer();

	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		Position probingPosition(piecePosition);

		for (size_t(i) = 0; i < 8; i++)
		{
			iterate(probingPosition, cycle);
			Piece* targetPiece = board[probingPosition].piece;

			// break cycle loop if out of bord bounds or own piece at target position
			if (!board.on(probingPosition))
				break;

			else if (targetPiece != nullptr)
			{
				// break if own piece at target position
				if (!board.isOpponent(player, targetPiece))
					break;
				// prevent additional iteration if facing opponent at target
				else
					i = 7;
			}

			piece->add2PossibleMoves(probingPosition);
		}
	}
}

// -------------------------->
void DiagonalMover::iterate(Position& probingPosition, const int& cycle)
{
	std::string binary = std::bitset<8>(cycle).to_string();
	crementFuncs[char2Int(binary[6])](probingPosition[0]), crementFuncs[char2Int(binary[7])](probingPosition[1]);
}

void DiagonalMover::probe(const Position& piecePosition, Board& board)
{
	Piece* piece = board[piecePosition].piece;
	int player = piece->getPlayer();

	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		Position probingPosition(piecePosition);
		
		for (size_t(i) = 0; i < 8; i++)
		{
			iterate(probingPosition, cycle);
			Piece* targetPiece = board[probingPosition].piece;

			// break cycle loop if out of bord bounds or own piece at target position
			if (!board.on(probingPosition))
				break;

			else if (targetPiece != nullptr)
			{
				// break if own piece at target position
				if (!board.isOpponent(player, targetPiece))
					break;
				// prevent additional iteration if facing opponent at target
				else
					i = 7;
			}

			piece->add2PossibleMoves(probingPosition);
		}
	}
}