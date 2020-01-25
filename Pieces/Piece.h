#pragma once
#include <vector>
#include <map>
#include <utility>
#include <algorithm>
#include <iterator>

#include "../BlockingCache.h"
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
	BlockingCache blocked; // contains solely movers
	BlockingCache blockedBy; // solely used by movers, to be potentially refactored to seperate mover subclass
/*  ----------------------------------*/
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

	// WIP
	void printMoveVec() const;
};

