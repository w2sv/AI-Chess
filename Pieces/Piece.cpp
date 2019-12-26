#include "Piece.h"

const WorthMap Piece::pieceWorths = { {"Pawn", 1},  {"Knight", 5}, {"Bishop", 5}, {"Rook", 8}, {"Queen", 10}, {"King", 1000} };

Piece::Piece(const bool& player, const std::string& name)
	: name(name), 
	  player(player), 
	  worth(Piece::pieceWorths.at(name)), 
	  abbreviation(name[0]), 
	  draws(0), 
	  possibleMoves(new PositionVec)
{}

// OVERLOAD(S)
Piece& Piece::operator=(const Piece& piece)
{
	return *this;
}
// CONVENIENCE FUNCTION
void Piece::add2PossibleMoves(const Position& dest)
{
	this->possibleMoves->push_back(dest);
}

// GETTERS
char Piece::getAbbreviation() const
{
	return this->abbreviation;
}
std::string Piece::getName() const
{
	return this->name;
}
int Piece::getPlayer() const
{
	return this->player;
}
int Piece::getWorth() const
{
	return this->worth;
}

Piece::~Piece()
{
	delete this->possibleMoves;
}

void Piece::printMoveVec() const
{
	std::cout << "move vector" << this->name << ": " << std::endl;
	std::cout << this->possibleMoves->size() << std::endl;
	for (const Position& position : *this->possibleMoves)
		std::cout << position << std::endl;
}
