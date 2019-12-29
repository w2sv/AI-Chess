#include "MoveGetter.h"
#include "Pieces/MoverTypes.h"

void MoveGetter::getMoves(const Position& piecePosition, Board& board)
{
	Piece* piece = board[piecePosition];
	assert(piece != nullptr);
	
	if (piece->possibleMoves->size())
	{
		delete piece->possibleMoves; piece->possibleMoves = nullptr;
		piece->possibleMoves = new PositionVec;
	}

	switch (piece->getAbbreviation())
	{
	case 'P':
		{		
			Pawn pawn;
			pawn.probe(piecePosition, board);
			break;
		}
	case 'N':
		{
			Knight::probe(piecePosition, board);
			break;
		}
	case 'B':
		{
			DiagonalMover bishop;
			bishop.probe(piecePosition, board);
			break;
		}
	case 'R':
		{
			StraightMover rook;
			rook.probe(piecePosition, board);
			break;
		}
	case 'Q':
		{
			StraightMover straightQueen;
			DiagonalMover diagonalQueen;
			straightQueen.probe(piecePosition, board);
			diagonalQueen.probe(piecePosition, board);
			break;
		}
	case 'K':
		{
			King::probe(piecePosition, board);
			break;
		}
	}
	// piece->printMoveVec();
}
