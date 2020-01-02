#include "Piece.h"

const WorthMap Piece::pieceWorths = { {"Pawn", 1},  {"Knight", 5}, {"Bishop", 5}, {"Rook", 8}, {"Queen", 10}, {"Pawn Transformation", 10}, {"King", 10000} };

Piece::Piece(const bool& player, const std::string& name)
	: name(name), 
	  player(player), 
	  worth(Piece::pieceWorths.at(name)), 
	  abbreviation(name != "Knight" ? name[0] : (name[1]-32)), 
	  draws(0), 
	  possibleMoves(new PositionVec)
{}
Piece::Piece(const Piece& original)
	: name(original.name), 
	  abbreviation(original.abbreviation),
	  worth(original.worth),
	  player(original.player),
	  draws(original.draws), 
	  possibleMoves(new PositionVec(*original.possibleMoves))
{}
Piece::~Piece()
{
	delete this->possibleMoves;
	this->possibleMoves = nullptr;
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
bool Piece::getPlayer() const
{
	return this->player;
}
int Piece::getWorth() const
{
	return this->worth;
}
// MOVE CONFIRMATION
bool Piece::inPosVec(const Position& position)
{
	return std::find(this->possibleMoves->begin(), this->possibleMoves->end(), position) != possibleMoves->end();
}
// WIP
void Piece::printMoveVec() const
{
	std::cout << this->name << ": ";

	for (auto position : *this->possibleMoves)
		std::cout << Utils::convIndizes2Position(position) << ", ";
	std::cout << std::endl;
}	