#include "King.h"

using namespace Utils;

void King::probe(const Position& position, Board& board)
{
	Piece* king = board[position];

	if (!king->draws)
		castle(position, king, board);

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
void King::castle(const Position& position, Piece*& king, Board& board)
{
	int player = king->getPlayer();
	for (int(i) = 0; i < 2; i++)
	{
		Piece* rook = board.retrievePiece(player, 'R', i);
		if (rook == nullptr)
			return;
		
		if (rook->draws != 0)
			continue;

		Position rookPosition(board.pieceMaps[player][rook]);

		int verticalDist = rookPosition[1] - position[1];
		bool negativeItDir = verticalDist < 0;
		crementByFunc horizontalDir = crementByFuncs[negativeItDir]; // king to rook

		// iterate from king + 1 in apt direction to rook - 1 in apt direction
		bool validity(1);
		for (int(j) = horizontalDir(position[1], 1); comparisons[verticalDist < 0](j, rookPosition[1]); crementFuncs[negativeItDir])
		{
			Position king2Rook(position[0], j);
			if (board[king2Rook] != nullptr)
			{
				validity = false; break;
			}

			Board copy(board);
			copy.movePiece(Draw(position, king2Rook));

			Piece* kingCopy = board.retrievePiece(player, 'K');
			if (Check::checkOffered(otherPlayer(player), kingCopy, copy))
			{
				validity = false; break;
			}
		}
		if (validity)
		{
			Position endPosition(position[0], horizontalDir(position[1], 2));
			std::cout << "appended " << endPosition << std::endl;
			king->add2PossibleMoves(endPosition);
		}
	}
}