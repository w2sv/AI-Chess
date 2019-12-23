#include "pch.h"
#include "Square.h"


Square::Square()
{
	this->hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	this->piece = nullptr;
}
void Square::display() const
{
	if (this->piece != nullptr)
	{
		int player_color = this->piece->getPlayer() == 1 ? 11 : 12;

		SetConsoleTextAttribute(hConsole, 15);
		std::cout << "|";
		SetConsoleTextAttribute(hConsole, player_color);
		std::cout << "   " << this->piece->getAbbreviation() << "\t";
		SetConsoleTextAttribute(hConsole, 15);
	}

	else
		std::cout << "|" << "\t";
}
Square::~Square()
{
	delete this->piece;
}
