#include "MoverTypes.h"

using namespace Utils;

void Mover::probe(const Position& piecePosition, Board& board)
{
	Piece* piece = board[piecePosition];

	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		Position probingPosition(piecePosition);

		for (size_t(i) = 0; i < 8; i++)
		{
			iterate(probingPosition, cycle);
			Piece* targetPiece = board[probingPosition];

			// break cycle loop if out of bord bounds
			if (!board.on(probingPosition))
				break;

			else if (targetPiece)
			{
				// break if own piece at target position
				if (!board.isOpponent(piece, targetPiece))
				{
					board[probingPosition]->blocked.append(1, piecePosition); // BUG ORIGIN WHEN APPENDING ROOK POSITION TO PAWN BLOCKED
					piece->blockedBy.append(1, probingPosition);

					break;
				}
				// prevent additional iteration if facing opponent at target
				else
				{
					board[probingPosition]->blocked.append(0, piecePosition);
					piece->blockedBy.append(0, probingPosition);

					i = 7;
				}
			}
			piece->append2PossibleMoves(probingPosition);
		}
	}
}
// -------------------------->
void StraightMover::iterate(Position& probingPosition, const int& cycle)
{
	crementFuncs[cycle / 2](probingPosition[cycle % 2]);
}
// -------------------------->
void DiagonalMover::iterate(Position& probingPosition, const int& cycle)
{
	std::string binary(std::bitset<8>(cycle).to_string());
	crementFuncs[char2Int(binary[6])](probingPosition[0]), crementFuncs[char2Int(binary[7])](probingPosition[1]);
}
