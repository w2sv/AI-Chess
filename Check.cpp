#include "Check.h"


bool Check::checkOffered(const bool& offeringPlayer, Board& board)
{
	// retrieve position of enemy king
	Position enemyKingPosition;
	for (const auto& pieceIterator : board.pieceMaps[Utils::otherPlayer(offeringPlayer)])
	{
		if (pieceIterator.first->getAbbreviation() == 'K')
			enemyKingPosition = pieceIterator.second;
	}

	computeMoveVecs(board);

	return false;
}