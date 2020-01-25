#pragma once
#include <algorithm>

#include "Position.h"
#include "Types.h"

class BlockingCache
{
public:
	PositionVec* opponent;
	PositionVec* own;
public:
	BlockingCache();
	BlockingCache(const BlockingCache& original);
	~BlockingCache();

	void append(const bool& own, const Position& position);
	void remove(bool own, const Position& position);

	void print(bool own) const;

	PositionVec*& operator[](const bool& ind);
	PositionVec* operator[](const bool& ind) const;
};
