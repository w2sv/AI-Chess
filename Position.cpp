#include "Position.h"

Position::Position(const int& i, const int& j)
	: i(i), j(j)
{}
Position::Position(const std::string& input)
{
	this->i = (int)input[1] - 49;
	this->j = (int)input[0] - 97;
}
Position::Position(const Position& position)
{
	this->i = position.i;
	this->j = position.j;
}
Position Position::normalize() const
{
	Position normalized(*this);
	for (int(i) = 0; i < 2; i++)
	{
		if (normalized[i] != 0)
			normalized[i] /= abs(normalized[i]);
	}
	
	return normalized;
}
// OVERLOADS
int& Position::operator[](const int& index)
{
	assert(index < 2);
	return index ? this->j : this->i;
}
int Position::operator[](const int& index) const
{
	assert(index < 2);
	return index ? this->j : this->i;
}
std::ostream& operator<<(std::ostream& out, const Position& position)
{
	out << position.i << " " << position.j;
	return out;
}
bool Position::operator==(const Position& object) const
{
	return this->i == object.i && this->j == object.j;
}
bool Position::operator!=(const Position& object) const
{
	return this->i != object.i || this->j != object.j;
}
Position& operator-(const Position& a, const Position& b)
{
	int i = a[0] - b[0]; int j = a[1] - b[1];
	Position difference(i, j);
	return difference;
}
void Position::operator+=(const Position& object)
{
	this->i += object.i; this->j += object.j;
}