#include "Position.h"

Position::Position(const int& i, const int& j)
	: i(i), j(j)
{}
Position::Position(const Position& position)
{
	this->i = position.i;
	this->j = position.j;
}

BoardPosition Position::toBoardPos() const
{
	return BoardPosition((*this)[0] + 1, (*this)[1] + 65);
}

// OVERLOADS
int& Position::operator[](const int& index)
{
	assert(index < 2);
	return index ? this->i : this->j;
}
int Position::operator[](const int& index) const
{
	assert(index < 2);
	return index ? this->i : this->j;
}
Position Position::operator=(const Position& position)
{
	return *this;
}
std::ostream& operator<<(std::ostream& out, const Position& position)
{
	out << position.i << " " << position.j << std::endl;
	return out;
}