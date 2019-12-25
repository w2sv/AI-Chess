#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <windows.h>
#include <assert.h>
#include <map>
#include <set>

#include "../Position.h"

typedef std::map<std::string, int> WorthMap;
typedef std::vector<Position> PositionVec;

class Piece
{
	const static WorthMap pieceWorths;

private:
	std::string name;
	std::string abbreviation;
	int worth;
	bool player;	

public:
	Piece(const bool& player, const std::string& name);

	int draws;
	PositionVec* possibleMoves;

	// OVERLOAD(S)
	Piece& operator=(const Piece& piece);

	// ATTRIBUTE GETTERS
	std::string getAbbreviation() const;
	std::string getName() const;
	int getPlayer() const;
	int getWorth() const;
	
	// CONVENIENCE FUNCTION
	void add2PossibleMoves(const Position& position);

	~Piece();

	// WIP
	void printMoveVec() const;
};

