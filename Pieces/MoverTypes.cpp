#include "MoverTypes.h"

// TODO: figure out way to abort function repetition

using namespace Utils;

bool StraightMover::iterate(Position& probingPosition, const int& player, const int& cycle, const Board& board)
{
	crementFuncs[cycle / 2](probingPosition[cycle % 2]);

	return board.isValidDestination(probingPosition, player);
}

void StraightMover::probe(const Position& piecePosition, Piece* piece, const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		std::cout << cycle << std::endl;
		Position probingPosition(piecePosition);

		// 0: 0, -1; 1: 0, 1; 2: -1, 0; 3: 1, 0
		if (StraightMover::iterate(probingPosition, piece->getPlayer() ,cycle, board))
		{
			for (int _ = 0; _ < 7; _++)
			{
				if (iterate(probingPosition, piece->getPlayer(), cycle, board))
				{
					piece->add2PossibleMoves(probingPosition);
					std::cout << "appended " << probingPosition << std::endl;
				}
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

void DiagonalMover::probe(const Position& piecePosition, Piece* piece, const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		std::cout << "cycle: " << cycle << std::endl;
		Position probingPosition(piecePosition);

		// 0: 0, -1; 1: 0, 1; 2: -1, 0; 3: 1, 0
		if (DiagonalMover::iterate(probingPosition, piece->getPlayer(), cycle, board))
		{
			std::cout << "Foo" << std::endl;
			for (int _ = 0; _ < 7; _++)
			{
				if (iterate(probingPosition, piece->getPlayer(), cycle, board))
				{
					std::cout << "about to append" << std::endl;
					Position appendPosition(probingPosition);
					piece->add2PossibleMoves(appendPosition);
					std::cout << "appended " << appendPosition << std::endl;
				}
					
				else
					break;
			}
		}
	}
}