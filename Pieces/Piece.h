#pragma once
#include <vector>
#include <map>
#include <utility>
#include <algorithm>
#include <iterator>

#include "../Position.h"

// to be removed after removal of printMoveVec:
#include <iostream>
#include <string>
#include "../Utils.h"


typedef std::map<std::string, int> WorthMap;
typedef std::vector<Position> PositionVec;

class Piece
{
private:
	std::string name;
	char abbreviation;
	int worth;
	bool player;	

	const static std::string moverPieces[3];
	const static std::map<std::string, int> maxPossibleMoves;
public:
	const static WorthMap pieceWorths;

	bool isMover;
	int draws;
	PositionVec* possibleMoves;
	PositionVec* blockedPieces;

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
	void add2BlockedPieces(const Position& blockedPiecePosition);

	~Piece();

	// WIP
	void printMoveVec() const;
};

