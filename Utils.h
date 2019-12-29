#pragma once
#include <math.h>
#include <functional>

#include "Position.h"

namespace Utils
{
	/* DIFFERENCE COMPUTATIONS */

	/* row/column difference computation methods, depending on dim argument */
	unsigned int absdDiff(int* oldPos, int* newPos, bool dim);
	int difference(int* oldPos, int* newPos, bool dim);

	/* CREMENTION */

	inline void increment(int& x);
	inline void decrement(int& x);
	
	typedef std::function<void(int&)> crementFunc;


	int incrementBy(int targetval, const int& factor);
	int decrementBy(int targetval, const int& factor);
	
	typedef std::function<int(int, const int&)> crementByFunc;


	static crementFunc crementFuncs[2] = { increment, decrement }; // player 0 has to increment
	static crementByFunc crementByFuncs[2] = { incrementBy, decrementBy };

	/* CONVERSION */

	int char2Int(char& charInt);

	std::string convIndizes2Position(const Position& position);

	/* PLAYER SWITCHING */
	bool otherPlayer(const bool& player);
}