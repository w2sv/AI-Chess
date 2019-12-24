#include "Bishop.h"
#include "../../Board.h"

Bishop::Bishop(const bool& player)
	: Piece("Bishop", player, 5) {}

void Bishop::getMoves(const Board& board)
{
	probe(board);
}

void Bishop::probe(const Board& board)
{
	for (int(cycle) = 0; cycle < 4; cycle++)
	{
		// determine cremention, i.e. moving direction by indexing binary of current cycle number; 0: 0,0, 1: 0,1 2: 1,0, 3: 1,1
		std::string binary = std::bitset<8>(cycle).to_string();

		Position probingPosition = this->position;
		int& i = probingPosition.first; int& j = probingPosition.second;

		// append as long as within board bounds, not confronting piece of any kind
		for (i, j; (i < 8) & (i >= 0) & (j < 8) & (j >= 0) & board[probingPosition].piece == nullptr; crementFuncs[char2Int(binary[6])](i), crementFuncs[char2Int(binary[7])](j))
			add2MoveVec(probingPosition);

		// append if piece came across pertaining to opponent
		if (board[probingPosition].piece != nullptr && board.isOpponent(probingPosition, this->player))
			add2MoveVec(probingPosition);
	}
}