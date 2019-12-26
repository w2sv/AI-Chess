#include "Bishop.h"

void Bishop::probe(const Position& piecePosition, Piece* piece, Board& board)
{
	DiagonalMover::probe(piecePosition, piece, board);
}