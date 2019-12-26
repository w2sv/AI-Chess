#include "MoveGetter.h"
#include "Board.h"

MoveGetter::MoveGetter(Board board, Position piecePosition)
	: board(board), piecePosition(piecePosition), piece(*board[piecePosition].piece)
{
	assert(board[piecePosition].piece != nullptr);
	std::cout << "move getter piece: " << this->piece.getName() << "; abbreviation: " << this->piece.getAbbreviation() << std::endl;
}

void MoveGetter::getMoves()
{
	Piece* piece_ptr = &this->piece;
	switch (this->piece.getAbbreviation())
	{
	case 'P':
		{
		std::cout << "pawn getting" << std::endl;
		
			Pawn pawn(piecePosition, piece_ptr, board);
			pawn.probe();
			break;
		}
	case 'B':
		{
			Bishop bishop;
			bishop.probe(piecePosition, piece_ptr, board);
			break;
		}
	}
}
