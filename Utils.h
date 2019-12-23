#pragma once
#include <math.h>
#include <functional>

namespace Utils
{
	/* DIFFERENCE COMPUTATIONS */
	
	/* row/column difference computation methods, depending on dim argument */
	unsigned int absdDiff(int* oldPos, int* newPos, bool dim)
	{
		return abs(*(oldPos + dim) - *(newPos + dim));
	}
	int difference(int* oldPos, int* newPos, bool dim)
	{
		return *(newPos + dim) - *(oldPos + dim);
	}

	/* CREMENTION */

	auto increment = [](int& x) { x++; };
	auto decrement = [](int& x) {x--; };
	using crementFunc = std::function<void(int&)>;
	crementFunc crementFuncs[2] = { increment, decrement };


	int incrementBy(int targetval, const int& factor)
	{
		return targetval + factor;
	}
	int decrementBy(int targetval, const int& factor)
	{
		return targetval - factor;
	}
	using crementByFunc = std::function<int(int, const int&)>;
	crementByFunc crementByFuncs[2] = { incrementBy, decrementBy };

	/* CONVERSION */

	int char2Int(char& charInt)
	{
		return (int)charInt - 48;
	}
	/*int* ind2Array(const int& i, const int& j)
	{
		int arr[2] = { i,j };
		return arr;
	}*/
}
