#include "MoverTypes.h"

// TODO: figure out way to abort function repetition

using namespace Utils;

bool StraightMover::iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board)
{
	crementFuncs[cycle / 2](probingPosition[cycle % 2]);

	return board.isValidDestination(probingPosition, player);
}

void StraightMover::probe(const Position& piecePosition, const Board& board)
{
	Piece* piece = board[piecePosition].piece; // copy / reference

	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		Position probingPosition(piecePosition);

		// 0: 0, -1; 1: 0, 1; 2: -1, 0; 3: 1, 0
		if (iterate(probingPosition, piece->getPlayer() ,cycle, board))
		{
			for (int _ = 0; _ < 7; _++)
			{
				if (iterate(probingPosition, piece->getPlayer(), cycle, board))
					piece->add2PossibleMoves(probingPosition);
				else
					break;
			}
		}
	}
}

// -------------------------->
bool DiagonalMover::iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board)
{
	std::string binary = std::bitset<8>(cycle).to_string();
	crementFuncs[char2Int(binary[6])](probingPosition[0]), crementFuncs[char2Int(binary[7])](probingPosition[1]);

	return board.isValidDestination(probingPosition, player);
}

void DiagonalMover::probe(const Position& piecePosition, const Board& board)
{
	Piece* piece = board[piecePosition].piece; // copy / reference

	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		Position probingPosition(piecePosition);

		// 0: 0, -1; 1: 0, 1; 2: -1, 0; 3: 1, 0
		if (iterate(probingPosition, piece->getPlayer(), cycle, board))
		{
			for (int _ = 0; _ < 7; _++)
			{
				if (iterate(probingPosition, piece->getPlayer(), cycle, board))
					piece->add2PossibleMoves(probingPosition);
				else
					break;
			}
		}
	}
}