#pragma once
#include <algorithm>

#include "Position.h"
#include "Types.h"

class BlockingCache
{
private:
	PositionVec* opponent;
	PositionVec* own;
public:
	BlockingCache();
	BlockingCache(const BlockingCache& original);
	~BlockingCache();

	void append(bool own, const Position& position);
	void remove(bool own, const Position& position);

	void reset(bool own);

	PositionVec* operator[](bool ind);
	PositionVec*& at(bool ind);
};
