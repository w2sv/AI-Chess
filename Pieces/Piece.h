#pragma once
#include <vector>
#include <map>
#include <algorithm>

#include "../Position.h"

// to be removed after removal of printMoveVec:
#include <iostream>
#include <string>
#include "../Utils.h"

typedef std::map<std::string, int> WorthMap;
typedef std::vector<Position> PositionVec;

class Piece
{
	const static WorthMap pieceWorths;

private:
	std::string name;
	char abbreviation;
	int worth;
	bool player;	

public:
	int draws;
	PositionVec* possibleMoves;

	Piece(const bool& player, const std::string& name);
	Piece(const Piece& original);

	// GETTERS
	char getAbbreviation() const;
	std::string getName() const;
	bool getPlayer() const;
	int getWorth() const;
	
	// MOVE CONFIRMATION
	bool inPosVec(const Position& position);

	// CONVENIENCE FUNCTION
	void add2PossibleMoves(const Position& position);

	~Piece();

	// WIP
	void printMoveVec() const;
};

