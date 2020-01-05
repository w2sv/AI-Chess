#include "Check.h"


bool Check::checkOffered(const bool& offeringPlayer, Piece* endangeredKing, Board& board)
{
	// retrieve position of enemy king
	Position kingPosition(board.pieceMaps[Utils::otherPlayer(offeringPlayer)][endangeredKing]);

	// compute move vector for each piece pertaining to potentially offering player, return true if king position amongst vector elements
	PieceMap::const_iterator mapIt;
	for (mapIt = board.pieceMaps[offeringPlayer].cbegin(); mapIt != board.pieceMaps[offeringPlayer].cend(); mapIt++)
	{
		Piece* piece = mapIt->first; Position piecePosition(mapIt->second);
		MoveGetter::getMoves(piecePosition, board);
		
		if (piece->inPosVec(kingPosition)) // king position getting completely corrupted due to deletion at second function invocation
			return true;
	}
	return false;
}
bool Check::checkOfferedSpecific(const Position& endangeredKingPos, const Position& newPos, PositionVec& endangeringPieces, Board& board)
{
	MoveGetter::getMoves(newPos, board);

	endangeringPieces.push_back(newPos);
	PositionVec::iterator it;
	for (it = endangeringPieces.begin(); it != endangeringPieces.end(); it++)
	{
		PositionVec* possibleMoves = board[*it]->possibleMoves;
		if (std::find(possibleMoves->begin(), possibleMoves->end(), endangeredKingPos) != possibleMoves->end())
			return true;
	}
	return false;
}
bool Check::checkMate(const bool& endangeredPlayer, Piece* endangeredKing, Board& board)
{
	// iterate through pieces of endangered player
	PieceMap::const_iterator mapIt;
	for (mapIt = board.pieceMaps[endangeredPlayer].begin(); mapIt != board.pieceMaps[endangeredPlayer].end(); mapIt++)
	{
		Position piecePosition(mapIt->second);
		
		MoveGetter::getMoves(piecePosition, board);
		PositionVec* moveVec = board[piecePosition]->possibleMoves;
		
		if (moveVec->size())
		{
			PositionVec::const_iterator moveIt;

			// iterate through possible moves of piece
			for (moveIt = moveVec->cbegin(); moveIt != moveVec->cend(); moveIt++)
			{
				// execute move, check if check persists 
				Board copy(board);
				
				copy.movePiece(Draw(piecePosition, *moveIt));
				
				Piece* endangeredKingCopy = copy.retrievePiece(endangeredPlayer, 'K');

				bool persistingCheck = Check::checkOffered(Utils::otherPlayer(endangeredPlayer), endangeredKingCopy, copy);
				if (!persistingCheck)
					return false;
			}
		}
	}
	return true;
}