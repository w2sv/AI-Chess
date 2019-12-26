#include "MoveGetter.h"
#include "Board.h"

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
			bishop.probe(piecePosition, piece, board);
			break;
		}
	}
}
