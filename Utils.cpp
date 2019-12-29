#include "Utils.h"

unsigned int Utils::absdDiff(int* oldPos, int* newPos, bool dim)
{
	return abs(*(oldPos + dim) - *(newPos + dim));
}

int Utils::difference(int* oldPos, int* newPos, bool dim)
{
	return *(newPos + dim) - *(oldPos + dim);
}


// CREMENTION
inline void Utils::increment(int& x) {x++;}
inline void Utils::decrement(int& x) {x--;}

int Utils::incrementBy(int targetval, const int& factor)
{
	return targetval + factor;
}

int Utils::decrementBy(int targetval, const int& factor)
{
	return targetval - factor;
}

// CONVERSION
int Utils::char2Int(char& charInt)
{
	return (int)charInt - 48;
}
std::string Utils::convIndizes2Position(const Position& position)
{
	std::string returnString = "";
	returnString += (char)position[1] + 97;
	returnString += (char)position[0] + 49;

	return returnString;
}

// PLAYER SWITCHING
bool Utils::otherPlayer(const bool& player)
{
	return -1 * player + 1;
}