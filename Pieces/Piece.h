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

	// matrix indexing:
	// [0] -> opponent, [1] -> own 
	PositionVec** blocked; // contains solely movers
	PositionVec** blockedBy; // solely used by movers, to be potentially refactored to seperate mover subclass
/*  ----------------------------------*/
private:
	void initPosVecMat(bool blocking);
	void copyPosVecMat(bool blocking, const Piece& original);
	void deletePositionMat(bool blocking);
public:
	Piece(const bool& player, const std::string& name);
	Piece(const Piece& original);

	~Piece();

	// GETTERS
	char getAbbreviation() const;
	std::string getName() const;
	bool getPlayer() const;
	int getWorth() const;
	
	// MOVE CONFIRMATION
	bool inPosVec(const Position& position);

	// CONVENIENCE FUNCTION
	void append2PossibleMoves(const Position& position);
	void append2Blocked(bool own, const Position& position);
	void append2BlockedBy(bool own, const Position& position);

	void removeFromBlockingVec(bool blocked, bool own, const Position& position);

	void resetBlockingVec(bool blocked, bool own);

	// WIP
	void printMoveVec() const;
	void printBlockingVec(bool blocked, bool own) const;
};

