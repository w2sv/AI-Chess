#include "MoveGetter.h"
#include "Pieces/MoverTypes.h"

void MoveGetter::getMoves(Board& board, const Position& piecePosition)
{
	assert(board[piecePosition] != nullptr);
	Piece* piece = board[piecePosition];

	switch (piece->getAbbreviation())
	{
	/*case 'P':
		{
		std::cout << "pawn getting" << std::endl;
		
			Pawn pawn(piecePosition, piece, board);
			pawn.probe();
			break;
		}*/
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
