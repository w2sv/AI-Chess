#pragma once
#include <functional>

#include "Position.h"

namespace Utils
{
	/* CREMENTION */

	/// player 0 incrementing

	inline void increment(int& x);
	inline void decrement(int& x);
	typedef std::function<void(int&)> crementFunc;


	int incrementBy(int targetval, const int& factor);
	int decrementBy(int targetval, const int& factor);
	typedef std::function<int(int, const int&)> crementByFunc;

	static crementFunc crementFuncs[2] = { increment, decrement };
	static crementByFunc crementByFuncs[2] = { incrementBy, decrementBy };

	/* CONVERSION */

	int char2Int(char& charInt);

	std::string convIndizes2Position(const Position& position);

	/* PLAYER SWITCHING */
	bool otherPlayer(const bool& player);

	/* COMPARISON */

	bool biggerThan(const int& left, const int& right);
	bool smallerThan(const int& left, const int& right);

	typedef std::function<bool(const int&, const int&)> comparison;

	static comparison comparisons[2] = { biggerThan, smallerThan};
}