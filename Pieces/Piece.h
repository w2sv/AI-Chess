#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <windows.h>
#include <assert.h>
#include <map>


typedef std::pair<int, int> Position;
typedef std::map<std::string, int> WorthMap;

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
	std::vector<Position>* possibleMoves;

	// OVERLOAD(S)
	Piece& operator=(const Piece& piece);

	// ATTRIBUTE GETTERS
	std::string getAbbreviation() const;
	std::string getName() const;
	int getPlayer() const;
	int getWorth() const;
	
	// CONVENIENCE FUNCTION
	void add2MoveVec(const Position& position);

	~Piece();

	// WIP
	void printMoveVec() const;
};

