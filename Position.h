#pragma once
#include <iostream>
#include <assert.h>
#include <utility>

class Position
{
private:
	int i; int j;
public:
	Position(const int& i, const int& j);
	Position(const std::string& input);
	Position(const Position& position);
	Position() {}

	// OVERLOADS
	int& operator[](const int& index);
	int operator[](const int& index) const;
	Position operator=(const Position& position);
	bool operator==(const Position& object) const; // only due to unfathomable bug
	friend std::ostream& operator<<(std::ostream& out, const Position& position);
};

