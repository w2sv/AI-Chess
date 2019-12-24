#pragma once
#include <string>
#include <vector>
#include <utility>
#include <windows.h>
#include <assert.h>

// forward declaration to enable circular dependency
class Board;

typedef std::pair<int, int> Position;

class Piece
{
private:
	std::string name;
	std::string abbreviation;
	int worth;
protected:
	Piece(const std::string& name, const bool& player, const int& worth);
	bool player;
public:
	Piece() = delete;

	int draws;
	Position position;
	std::vector<Position>* possibleMoves;

	// OVERLOAD(S)
	Piece& operator=(const Piece& piece);

	// ATTRIBUTE GETTERS
	std::string getAbbreviation() const;
	std::string getName() const;
	int getPlayer() const;
	int getWorth() const;

	// CONVENIENCE FUNCTION
	void add2MoveVec(const Position& dest);

	// PURE VIRTUAL FUNCTION
	virtual void getMoves(const Board& board) {}
	
	// VIRTUAL DESTRUCTOR
	virtual ~Piece();
};

