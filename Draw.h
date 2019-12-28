#pragma once
#include "Position.h"

class Draw
{
private:
	Position start;
	Position end;
public:
	Draw(const Position& start, const Position& end);
	
	// OVERLOADS
	Position operator[](const int& index) const;
	friend std::ostream& operator<<(std::ostream& out, const Draw& draw);
};

