#include "MoveGetter.h"
#include "Board.h"

MoveGetter::MoveGetter(const Board& board, const Position& piecePosition)
	: board(board), piecePosition(piecePosition), piece(board[piecePosition].piece)
{}

void MoveGetter::getMoves()
{
	switch (this->piece->getAbbreviation())
	{
	case 'P':
		{
			Pawn pawn(piecePosition, piece, board);
			pawn.probe();
			break;
		}
	case 'B':
		{
			Bishop bishop;
			bishop.probe(piecePosition, piece, board);
			break;
		}
	}
}
