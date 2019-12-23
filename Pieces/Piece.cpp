#include "../pch.h"
#include "Piece.h"
// #include "../../Board.h"

Piece::Piece(const std::string& name, const bool& player, const int& worth)
{
	this->name = name;
	this->player = player;
	this->abbreviation = name.substr(0, 1);
	this->draws = 0;
	this->possibleMoves = new std::vector<Position>;
}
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
