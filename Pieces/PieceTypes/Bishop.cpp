#include "Bishop.h"

void Bishop::probe(const Position& piecePosition, Board& board)
{
	DiagonalMover::probe(piecePosition, board);
}