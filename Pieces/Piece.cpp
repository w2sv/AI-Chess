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
	  possibleMoves(new PositionVec)
{
	for (int(blocking) = 0; blocking < 2; blocking++)
		initPosVecMat(blocking);

	this->possibleMoves->reserve(maxPossibleMoves.at(this->name));
	this->isMover = std::find(std::begin(moverPieces), std::end(moverPieces), this->name) != std::end(moverPieces);
}
void Piece::initPosVecMat(bool blocking)
{
	PositionVec** initMat = blocking ? this->blocked : this->blockedBy;

	initMat = new PositionVec*;

	for (int(i) = 0; i < 2; i++)
		*(initMat + i) = new PositionVec;
}
Piece::Piece(const Piece& original)
	: name(original.name), 
	  abbreviation(original.abbreviation),
	  worth(original.worth),
	  player(original.player),
	  draws(original.draws), 
	  isMover(original.isMover),
	  possibleMoves(new PositionVec(*original.possibleMoves))
{
	for (bool(blocking) = 0; blocking < 2; blocking++)
		copyPosVecMat(blocking, original);

	this->possibleMoves->reserve(maxPossibleMoves.at(this->name));
}
void Piece::copyPosVecMat(bool blocked, const Piece& original)
{
	if (!blocked && !this->isMover)
		return;

	PositionVec** initMat = blocked ? this->blocked : this->blockedBy;
	PositionVec** copyMat = blocked ? original.blocked : original.blockedBy;

	initMat = new PositionVec*;
	for (int(i) = 0; i < 2; i++)
	{
		PositionVec* copyVec = copyMat[i];
		*(initMat + i) = new PositionVec(*copyVec);
	}
}
void Piece::deletePositionMat(bool blocking)
{
	if (!blocking && !this->isMover)
		return;

	PositionVec** delMat = blocking ? this->blocked : this->blockedBy;

	for (int(i) = 0; i < 2; i++)
		delete *(delMat + i);
	
	delete[] delMat;
}
Piece::~Piece()
{
	for (int(i) = 0; i < 2; i++)
		deletePositionMat(i);

	delete possibleMoves; possibleMoves = nullptr;
}
// CONVENIENCE FUNCTION
void Piece::append2PossibleMoves(const Position& dest)
{
	this->possibleMoves->push_back(dest);
}
void Piece::append2Blocked(bool own, const Position& position)
{
	this->blocked[own]->push_back(position);
}
void Piece::append2BlockedBy(bool own, const Position& position)
{
	this->blockedBy[own]->push_back(position);
}
void Piece::removeFromBlockingVec(bool blocked, bool own, const Position& position)
{
	PositionVec** removeMat = blocked ? this->blocked : this->blockedBy;
	PositionVec* removeVec = this->blocked[own];
	removeVec->erase(std::remove(removeVec->begin(), removeVec->end(), position), removeVec->end());
}
void Piece::resetBlockingVec(bool blocked, bool own)
{
	PositionVec** resetMat = blocked ? this->blocked : this->blockedBy;
	PositionVec* resetVec = resetMat[own];

	delete resetVec;
	resetVec = new PositionVec;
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
void Piece::printBlockingVec(bool blocked, bool own) const
{
	std::string possession = own ? "Own" : "Opponent";
	std::string blocking = blocked ? "Blocked" : "BlockedBy";

	PositionVec** printMat = blocked ? this->blocked : this->blockedBy;
	PositionVec* printVec = printMat[own];

	if (printVec->size())
	{
		std::cout << possession << " " << blocking << " " << "pieces ";

		std::cout << this->getName() << ": " << std::endl;

		for (const auto& el : *printVec)
			std::cout << el << std::endl;

		Sleep(5000);
	}
}