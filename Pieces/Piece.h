#pragma once
#include <vector>
#include <map>
#include <utility>
#include <algorithm>
#include <iterator>

#include "../Position.h"
#include "../Types.h"

// to be removed after removal of printMoveVec:
#include <iostream>
#include <string>
#include "../Utils.h"

// WIP
#include <Windows.h>

typedef std::map<std::string, int> WorthMap;

class Piece
{
private:
	std::string name;
	char abbreviation;
	int worth;
	bool player;	

	const static WorthMap pieceWorths;
	const static std::map<std::string, int> maxPossibleMoves;
public:
	const static std::string moverPieces[3];

	bool isMover;
	int draws;
	PositionVec* possibleMoves;
	
	PositionVec** blocking; // contains solely movers
	PositionVec** blockedBy; // solely used by movers, to be potentially refactored to seperate mover subclass
/*  ----------------------------------*/
private:
	void initPosVecMat(bool blocking);
	void copyPosVecMat(bool blocking);
public:
	Piece(const bool& player, const std::string& name);
	Piece(const Piece& original);

	~Piece();

	void resetOwnBlockedMovers();
	void resetOpponentBlockedMovers();

	// GETTERS
	char getAbbreviation() const;
	std::string getName() const;
	bool getPlayer() const;
	int getWorth() const;
	
	// MOVE CONFIRMATION
	bool inPosVec(const Position& position);

	// CONVENIENCE FUNCTION
	void add2PossibleMoves(const Position& position);
	void add2OwnBlockedMovers(const Position& blockedPiecePosition);
	void add2OpponentBlockedMovers(const Position& blockedPiecePosition);

	// WIP
	void printMoveVec() const;
	void printBlockedPiecesVec(bool own) const;
};

