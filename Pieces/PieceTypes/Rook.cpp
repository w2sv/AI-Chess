#include "Rook.h"
#include "../../Board.h"

Rook::Rook(const bool& player)
	: StraightMover("Rook", player, 8) {}

void Rook::getMoves(const Board& board)
{
	probe(board);
}