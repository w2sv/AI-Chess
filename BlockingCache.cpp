#include "BlockingCache.h"


BlockingCache::BlockingCache()
{
	this->opponent = new PositionVec;
	this->own = new PositionVec;
}
BlockingCache::BlockingCache(const BlockingCache& original)
{
	this->opponent = new PositionVec(*original.opponent);
	this->own = new PositionVec(*original.own);
}
BlockingCache::~BlockingCache()
{
	delete this->opponent; this->opponent = nullptr;
	delete this->own; this->own = nullptr;
}
void BlockingCache::append(bool own, const Position& position)
{
	(*this)[own]->push_back(position);
}
void BlockingCache::remove(bool own, const Position& position)
{
	(*this)[own]->erase(std::remove((*this)[own]->begin(), (*this)[own]->end(), position), (*this)[own]->end());
}
void BlockingCache::reset(bool own)
{
	delete (*this)[own];
	(*this).at(own) = new PositionVec;
}
PositionVec* BlockingCache::operator[](bool ind)
{
	return ind ? this->own : this->opponent;
}
PositionVec*& BlockingCache::at(bool ind)
{
	return ind ? this->own : this->opponent;
}