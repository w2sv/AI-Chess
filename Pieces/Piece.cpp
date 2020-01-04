#include "Piece.h"

const std::string Piece::moverPieces[3] = { "Queen", "Bishop", "Rook" };
const WorthMap Piece::pieceWorths = { {"Pawn", 1},  {"Knight", 5}, {"Bishop", 5}, {"Rook", 8}, {"Queen", 10}, {"Pawn Transformation", 10}, {"King", 10000} };
const std::map<std::string, int> Piece::maxPossibleMoves = { {"Pawn", 4}, {"King", 8 }, {"Knight", 8}, {"Bishop", 13}, {"Rook", 14}, {"Queen", 27} };

Piece::Piece(const bool& player, const std::string& name)
	: name(name), 
	  player(player), 
	  worth(Piece::pieceWorths.at(name)), 
	  abbreviation(name != "Knight" ? name[0] : (name[1]-32)), 
	  draws(0), 
	  possibleMoves(new PositionVec),
	  blockedPieces(new PositionVec)
{
	// this->possibleMoves->reserve(maxPossibleMoves.at(this->name));
	// this->blockedPieces->reserve(4); // both rooks, queen + 1 bishop at max
	this->isMover = std::find(std::begin(moverPieces), std::end(moverPieces), this->name) != std::end(moverPieces);
}
Piece::Piece(const Piece& original)
	: name(original.name), 
	  abbreviation(original.abbreviation),
	  worth(original.worth),
	  player(original.player),
	  draws(original.draws), 
	  isMover(original.isMover),
	  possibleMoves(new PositionVec(*original.possibleMoves)),
	  blockedPieces(new PositionVec(*original.blockedPieces))
{
	this->possibleMoves->reserve(maxPossibleMoves.at(this->name));
}
Piece::~Piece()
{
	delete blockedPieces; blockedPieces = nullptr;

	delete possibleMoves; possibleMoves = nullptr;
}
// CONVENIENCE FUNCTION
void Piece::add2PossibleMoves(const Position& dest)
{
	this->possibleMoves->push_back(dest);
}
void Piece::add2BlockedPieces(const Position& blockedPiecePosition)
{

	if (std::find(blockedPieces->begin(), blockedPieces->end(), blockedPiecePosition) == blockedPieces->end()) // !
		this->blockedPieces->push_back(blockedPiecePosition);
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