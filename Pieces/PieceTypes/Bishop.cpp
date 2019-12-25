#include "Bishop.h"

void Bishop::probe(const Position& piecePosition, Piece* piece, const Board& board)
{
	DiagonalMover::probe(piecePosition, piece, board);
}