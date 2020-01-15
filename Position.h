#pragma once
#include <iostream>
#include <assert.h>
#include <utility>
#include <math.h>

class Position
{
private:
	int i; int j;
public:
	Position(const int& i, const int& j);
	Position(const std::string& input);
	Position(const Position& position);
	Position() {}

	Position normalize() const;

	// OVERLOADS
	int& operator[](const int& index);
	int operator[](const int& index) const;
	bool operator==(const Position& object) const;
	bool operator!=(const Position& object) const;
	void operator+=(const Position& object);
	friend std::ostream& operator<<(std::ostream& out, const Position& position);
	friend Position& operator-(const Position& a, const Position& b);
};