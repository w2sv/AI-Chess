#include "Queen.h"
#include "../../Board.h"

Queen::Queen(const bool& player)
	: DiagonalMover("Queen", player, 10) {}

void Queen::getMoves(const Board& board)
{
	DiagonalMover::probe(board);
	StraightMover::probe(board);
}