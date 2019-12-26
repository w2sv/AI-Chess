#include "MoveGetter.h"
#include "Pieces/MoverTypes.h"

void MoveGetter::getMoves(const Position& piecePosition, Board& board)
{
	Piece* piece = board[piecePosition];
	assert(piece != nullptr);

	switch (piece->getAbbreviation())
	{
	case 'P':
		{		
			Pawn pawn(piecePosition, board);
			pawn.probe();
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
	}
	
}
