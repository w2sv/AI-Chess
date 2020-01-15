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
				
				copy.executeMove(Draw(piecePosition, *moveIt));
				
				Piece* endangeredKingCopy = copy.retrievePiece(endangeredPlayer, 'K');

				bool persistingCheck = Check::checkOffered(Utils::otherPlayer(endangeredPlayer), endangeredKingCopy, copy);
				if (!persistingCheck)
					return false;
			}
		}
	}
	return true;
}
// ----------------------->
Piece* Check::checkOfferedSpecific(const Position& endangeredKingPos, const Position& newPos, PositionVec& endangeringPiecePositions, Board& board)
{
	// possibleMoves vecs of blocked pieces already computed anew
	// move already executed since proved to be valid

	/// computes move vec for moved piece, queries enemy king position 
	/// amongst moved piece move vec + those of the pieces formerly blocked by it

	MoveGetter::getMoves(newPos, board);

	endangeringPiecePositions.push_back(newPos);
	PositionVec::iterator endangeringPieceIt;
	
	for (endangeringPieceIt = endangeringPiecePositions.begin(); endangeringPieceIt != endangeringPiecePositions.end(); endangeringPieceIt++)
	{
		PositionVec* possibleMoves = board[*endangeringPieceIt]->possibleMoves;
		
		PositionVec::const_iterator moveIt;
		
		moveIt = std::find(possibleMoves->begin(), possibleMoves->end(), endangeredKingPos);
		
		if (moveIt != possibleMoves->end())
			return board[*endangeringPieceIt];
	}
	return nullptr;
}
// --------------------->
bool Check::introducesOwnCheck(const Position& endangeredKingPos, const Draw& move, Board& board)
{
	Piece* movingPiece = board[move[0]];

	// check if king moving into check
	if (movingPiece->getName() == "King")
	{
		int opponent = Utils::otherPlayer(movingPiece->getPlayer());

		if (introducesOwnCheckKingMovement(opponent, move, board))
			return true;

		return false;
	}
	
	// check if check introduced by any enemy piece blocked by moved piece for all pieces but king
	else
	{
		Board copy(board);
		copy.executeMove(move);

		PositionVec blockedPiecesOpponent(*movingPiece->opponentBlockedMovers);

		PositionVec::iterator posIt;
		for (posIt = blockedPiecesOpponent.begin(); posIt != blockedPiecesOpponent.end(); posIt++)
		{
			std::cout << "FOO" << std::endl;
			MoveGetter::getMoves(*posIt, copy); // ! to be circumvented
			std::cout << "FOO1" << std::endl;

			PositionVec* possibleMoves = copy[*posIt]->possibleMoves;
			if (std::find(possibleMoves->begin(), possibleMoves->end(), endangeredKingPos) != possibleMoves->end())
				return true;
		}
		return false;
	}
}
bool Check::introducesOwnCheckKingMovement(const bool& opponent, const Draw& move, Board& board)
{
	PieceMap::iterator mapIt;
	
	for (mapIt = board.pieceMaps[opponent].begin(); mapIt != board.pieceMaps[opponent].end(); mapIt++)
	{
		Piece* piece = mapIt->first;
		Position piecePosition(mapIt->second);

		// non mover
		if (!piece->isMover)
		{
			if (piece->getName() == "Pawn")
			{
				if (Check::pawnThreatened(opponent, piecePosition, move[1]))
					return true;
			}
			else // -> King || Knight
			{
				MoveGetter::getMoves(piecePosition, board);

				if (piece->inPosVec(move[1]))
					return true;
			}
		}
		// mover
		else
		{
			if (piece->inPosVec(move[1]))
				return true;
		}
	}
	return false;
}
// ----------------------->
DrawVector Check::checkResolutions(const Position& endangeredKingPos, const Position& checkOfferingPiecePosition, Board& board)
{
	int endangeredPlayer = board[endangeredKingPos]->getPlayer();
	int endangeringPlayer = Utils::otherPlayer(endangeredPlayer);

	DrawVector resolutions;
	
	// probe for piece blocking if mover
	if (board[checkOfferingPiecePosition]->isMover)
		resolutions = moverResolutions(endangeredKingPos, checkOfferingPiecePosition, board);

	// try to take endangering piece
	PieceMap::iterator mapIt;
	for (mapIt = board.pieceMaps[endangeredPlayer].begin(); mapIt != board.pieceMaps[endangeredPlayer].end(); mapIt++)
	{
		Piece* piece = mapIt->first;
		if (piece->isMover || piece->getName() == "Knight")
		{
			Draw resolutionDraw(mapIt->second, checkOfferingPiecePosition);
			if (piece->inPosVec(checkOfferingPiecePosition) && !Check::introducesOwnCheck(endangeredKingPos, resolutionDraw, board))
				resolutions.push_back(resolutionDraw);
		}
		else if (piece->getName() == "Pawn")
		{
			Position pawnPos(mapIt->second);

			if (Check::pawnThreatened(endangeringPlayer, pawnPos, checkOfferingPiecePosition))
				resolutions.push_back(Draw(pawnPos, checkOfferingPiecePosition));
		}
	}

	// probe for king dodging
	MoveGetter::getMoves(endangeredKingPos, board);
	PositionVec* possibleMoves = board[endangeredKingPos]->possibleMoves;

	PositionVec::const_iterator posIt;
	for (posIt = possibleMoves->cbegin(); posIt != possibleMoves->cend(); posIt++)
	{
		Draw potentialResolution(endangeredKingPos, *posIt);

		if (!Check::introducesOwnCheckKingMovement(endangeringPlayer, potentialResolution, board))
			resolutions.push_back(potentialResolution);
	}
	return resolutions;
}
DrawVector Check::moverResolutions(const Position& endangeredKingPos, const Position& checkOfferingPiecePosition, Board& board)
{
	int endangeredPlayer = board[endangeredKingPos]->getPlayer();

	DrawVector resolutions;
	Position diff = checkOfferingPiecePosition - endangeredKingPos; Position direction = diff.normalize();

	Position inBetweenPos(endangeredKingPos);

	PieceMap::const_iterator mapIt;

	// iterate from kingPos up to one field before offering piece
	while (inBetweenPos != checkOfferingPiecePosition)
	{
		inBetweenPos += direction;

		std::cout << inBetweenPos << std::endl;

		// check for every piece except king if current field in move vec, append to resolutions if so and no new check resulting from move
		for (mapIt = board.pieceMaps[endangeredPlayer].cbegin(); mapIt != board.pieceMaps[endangeredPlayer].cend(); mapIt++)
		{
			std::string pieceType(mapIt->first->getName());
			if (pieceType != "King" && mapIt->first->inPosVec(inBetweenPos) || pieceType == "Pawn" && possiblePawnMove(mapIt->second, inBetweenPos, board))
			{
				if (!Check::introducesOwnCheck(endangeredKingPos, Draw(mapIt->second, inBetweenPos), board))
					resolutions.push_back(Draw(mapIt->second, inBetweenPos));
			}
		}
	}

	return resolutions;
}
// ------------------------>
bool Check::pawnThreatened(const bool& threateningPlayer, const Position& pawnPos, const Position& targetPos)
{
	Position diff = targetPos - pawnPos;

	int dVertical = abs(diff[1]);
	if (abs(diff[0]) == 1 && abs(dVertical) == 1)
	{
		if (threateningPlayer == 0 && dVertical > 0 || threateningPlayer == 1 && dVertical < 0)
			return true;
	}
	return false;
}
bool Check::possiblePawnMove(const Position& currentPos, const Position& target, const Board& board)
{
	Position diff = currentPos - target;
	int vertDiff = diff[0];
	int player = board[currentPos]->getPlayer();

	return !diff[1] && (!player && vertDiff == -1 || player == vertDiff);
}