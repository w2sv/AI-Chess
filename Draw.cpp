#include "Draw.h"

Draw::Draw(const Position& start, const Position& end)
	: start(start), 
	  end(end)
{}

Position Draw::operator[](const int& index) const
{
	return !index ? this->start : this->end;
}
bool Draw::operator==(const Draw& comparisonObj) const
{
	return this->start == comparisonObj.start && this->end == comparisonObj.end;
}
std::ostream& operator<<(std::ostream& out, const Draw& draw)
{
	out << draw.start << " " << draw.end;
	return out;
}