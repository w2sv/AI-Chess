#pragma once
#include "Position.h"

class Draw
{
private:
	Position start;
	Position end;
public:
	Draw(const Position& start, const Position& end);
	Draw() {}
	
	// OVERLOADS
	Position operator[](const int& index) const;
	bool operator==(const Draw& comparisonObj) const;
	friend std::ostream& operator<<(std::ostream& out, const Draw& draw);
};

