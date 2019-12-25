#include "Piece.h"

const WorthMap Piece::pieceWorths = { {"Pawn", 1},  {"Knight", 5}, {"Bishop", 5}, {"Rook", 8}, {"Queen", 10}, {"King", 1000} };

Piece::Piece(const bool& player, const std::string& name)
	: name(name), 
	  player(player), 
	  worth(Piece::pieceWorths.at(name)), 
	  abbreviation(name.substr(0, 1)), 
	  draws(0), 
	  possibleMoves(new std::vector<Position>)
{}

// OVERLOAD(S)
Piece& Piece::operator=(const Piece& piece)
{
	return *this;
}
// CONVENIENCE FUNCTION
void Piece::add2MoveVec(const Position& dest)
{
	this->possibleMoves->push_back(dest);
}

// GETTERS
std::string Piece::getAbbreviation() const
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

// VIRTUAL DESTRUCTOR
Piece::~Piece()
{
	delete this->possibleMoves;
}

void Piece::printMoveVec() const
{
	for (int(it) = 0; it < this->possibleMoves->size(); it++)
		std::cout << this->possibleMoves->at(it).first << " " << this->possibleMoves->at(it).second << std::endl;
}
