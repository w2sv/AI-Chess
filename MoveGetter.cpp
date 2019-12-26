#include "MoveGetter.h"
#include "Board.h"
#include "Pieces/MoverTypes.h"

void MoveGetter::getMoves(Board& board, const Position& piecePosition)
{
	assert(board[piecePosition].piece != nullptr);
	Piece* piece = board[piecePosition].piece;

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
			Bishop bishop;
			bishop.probe(piecePosition, board);
			break;
		}
	case 'R':
		{
			StraightMover straightMover;
			straightMover.probe(piecePosition, board);
		}
	}
	
}
