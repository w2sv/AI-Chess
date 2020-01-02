#include "Square.h"


Square::Square()
	: piece(nullptr)
{}
Square::~Square()
{
	delete this->piece;
}
