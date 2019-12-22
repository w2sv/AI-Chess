#pragma once
#include <string>
#include <vector>
#include <windows.h>
#include <assert.h>

#include "Board.h"
// class Board;

class Piece
{
private:
	std::string name;
	std::string abbreviation;
	int player;
	int worth;
protected:
	int position[2];
	/*struct probingPosition
	{
		int arr[2];
		probingPosition(const int* position);
		probingPosition& operator[](int);
	};*/
public:
	int draws;
	std::vector<std::pair<int, int>>* possible_moves;

	Piece(const std::string& name, const int& player, const int& worth);

	// OVERLOAD(S)
	Piece& operator=(const Piece& piece);

	// ATTRIBUTE GETTERS
	std::string getAbbreviation() const;
	std::string getName() const;
	int getPlayer() const;

	// PURE VIRTUAL FUNCTION
	virtual void getMoves(const Board& board) = 0;
};

