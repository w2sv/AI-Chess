#include "Piece.h"

const WorthMap Piece::pieceWorths = { {"Pawn", 1},  {"Knight", 5}, {"Bishop", 5}, {"Rook", 8}, {"Queen", 10}, {"King", 1000} };

Piece::Piece(const bool& player, const std::string& name)
	: name(name), 
	  player(player), 
	  worth(Piece::pieceWorths.at(name)), 
	  abbreviation(name != "Knight" ? name[0] : (name[1]-32)), 
	  draws(0), 
	  possibleMoves(new PositionVec)
{}

// CONVENIENCE FUNCTION
void Piece::add2PossibleMoves(const Position& dest)
{
	this->possibleMoves->push_back(dest);
}

bool Piece::inPosVec(const Position& position)
{
	return std::find(this->possibleMoves->begin(), this->possibleMoves->end(), position) != possibleMoves->end();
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

Piece::~Piece()
{
	delete this->possibleMoves;
}

void Piece::printMoveVec() const
{
	std::cout << "move vector " << this->name << ": " << std::endl;
	std::cout << "length: " << this->possibleMoves->size() << std::endl;

	for (auto position : *this->possibleMoves)
		//std::cout << position.toBoardPos().first << " " << position.toBoardPos().second << std::endl;
		std::cout << position << std::endl;
}	
