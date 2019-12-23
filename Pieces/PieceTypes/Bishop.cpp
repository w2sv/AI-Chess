#include "Bishop.h"
#include "../../Board.h"

Bishop::Bishop(const bool& player)
	: DiagonalMover("Bishop", player, 5) {}

void Bishop::getMoves(const Board& board)
{
	DiagonalMover::probe(board);
}