#pragma once
#include <iostream>
#include <assert.h>
#include <utility>

typedef std::pair<int, char> BoardPosition;

class Position
{
private:
	int i; int j;
public:
	Position(const int& i, const int& j);
	Position(const Position& position);

	BoardPosition toBoardPos() const;

	// OVERLOADS
	int& operator[](const int& index);
	int operator[](const int& index) const;
	Position operator=(const Position& position);
	friend std::ostream& operator<<(std::ostream& out, const Position& position);
};

