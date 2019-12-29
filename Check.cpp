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

	// compute move vector for each piece pertaining to potentially offering player, return true if king position amongst vector elements
	PieceMap::iterator it;
	for (it = board.pieceMaps[offeringPlayer].begin(); it != board.pieceMaps[offeringPlayer].end(); it++)
	{
		MoveGetter::getMoves(it->second, board);
		if (it->first->inPosVec(enemyKingPosition))
			return true;
	}

	return false;
}