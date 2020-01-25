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
void BlockingCache::append(const bool& own, const Position& position)
{	
	/// solely if position not yet present in respective cache

	PositionVec* appendVec = (*this)[own];

	if (std::find(appendVec->begin(), appendVec->end(), position) == appendVec->end())
		appendVec->push_back(position);
}
void BlockingCache::remove(bool own, const Position& position)
{
	(*this)[own]->erase(std::remove((*this)[own]->begin(), (*this)[own]->end(), position), (*this)[own]->end());
}
void BlockingCache::print(bool own) const
{
	for (int(i) = 0; i < (*this)[own]->size(); i++)
		std::cout << (*this)[own]->at(i) << std::endl;
}
PositionVec*& BlockingCache::operator[](const bool& ind)
{
	return ind ? this->own : this->opponent;
}
PositionVec* BlockingCache::operator[](const bool& ind) const
{
	return ind ? this->own : this->opponent;
}