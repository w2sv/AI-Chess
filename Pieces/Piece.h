#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <windows.h>
#include <assert.h>
#include <map>
#include <set>
#include <algorithm>

#include "../Position.h"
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
	Piece(const bool& player, const std::string& name);
	// Piece() {}

	int draws;
	PositionVec* possibleMoves;

	// ATTRIBUTE GETTERS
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

