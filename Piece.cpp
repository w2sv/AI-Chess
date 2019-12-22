#include "pch.h"
#include "Piece.h"

Piece::Piece(const std::string& name, const int& player, const int& worth)
{
	this->name = name;
	this->player = player;
	this->abbreviation = name.substr(0, 1);
	this->draws = 0;
	this->possible_moves = new std::vector<std::pair<int, int>>;
}
// OVERLOAD(S)
Piece& Piece::operator=(const Piece& piece)
{
	return *this;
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

/*Piece::probingPosition::probingPosition(const int* position)
{

}*/