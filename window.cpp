#include "Window.h"

Window::Window()
	: console(GetStdHandle(STD_OUTPUT_HANDLE))
{
	whiteOnBlack = 15;

	black = 11;
	white = 243;

	resizeWindow();

	SetConsoleTitle(TEXT("AIChess"));
}
void Window::resizeWindow()
{
	HWND console = GetConsoleWindow();
	RECT r;
	GetWindowRect(console, &r);     //stores the consoles current dimensions
	MoveWindow(console, r.left, r.top, 800, 800, TRUE);     // actual resizing
}
void Window::setColor(int color)
{
	SetConsoleTextAttribute(console, color);
}
void Window::clear()
{
	COORD topLeft = { 0, 0 };
	CONSOLE_SCREEN_BUFFER_INFO screen;
	DWORD written;

	GetConsoleScreenBufferInfo(console, &screen);
	FillConsoleOutputCharacterA(
		console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written
	);
	FillConsoleOutputAttribute(
		console, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE,
		screen.dwSize.X * screen.dwSize.Y, topLeft, &written
	);
	SetConsoleCursorPosition(console, topLeft);
}
void Window::reset(int duration, const Board& board)
{
	Sleep(duration);
	clear();
	display(board);
}
// -------------------------->
void Window::horizontalPadding(int nWhitespaces)
{
	for (int(i) = 0; i < nWhitespaces; i++)
		std::cout << ' ';
}
void Window::displayEdge()
{
	horizontalPadding(12);

	std::cout << "      ";
	for (int(i) = 0; i < 8; i++)
	{
		if (i < 7)
		{
			setColor(92); // tripping it up
			std::cout << char(65 + i) << "       "; // column characters
		}
		if (i == 7)
			std::cout << char(65 + i) << "    ";
	}
	setColor(15);
}
void Window::displaySquare(const Position& position, const Board& board)
{
	std::string invisibilityPlaceholder("XXXXXXX");

	Piece* piece = board[position];
	int background = (position[0] + position[1]) % 2 == 0 ? this->black : this->white;

	if (piece != nullptr)
	{
		int player_color = background + piece->getPlayer();

		std::cout << "|";
		setColor(player_color);
		std::cout << "   " << piece->getAbbreviation() << "   ";
		setColor(whiteOnBlack);
	}

	else
	{
		std::cout << "|";
		if (background > 12)
		{
			setColor(254);
			std::cout << invisibilityPlaceholder;
			setColor(black);
		}
		else
		{
			setColor(0);
			std::cout << invisibilityPlaceholder;
			setColor(black);
		}
	}
}
void Window::display(const Board& board)
{
	// vertical padding, string multiplication constructor not working for n < 10
	for (int(i) = 0; i < 5; i++)
		std::cout << std::endl;

	displayEdge();

	for (int(i) = 0; i < 8; i++)
	{
		std::cout << std::endl << std::endl;
		for (int(j) = 0; j < 8; j++)
		{
			// line number at beginning of line
			if (j == 0)
			{
				horizontalPadding(12);
				setColor(65);
				std::cout << i + 1 << " ";
				setColor(whiteOnBlack);
			}
			// squares
			displaySquare(Position(i, j), board);

			if (j == 7)
			{
				setColor(whiteOnBlack);
				std::cout << "|";
				setColor(65);
				std::cout << i + 1 << " ";
				setColor(whiteOnBlack);
			}
		}
		std::cout << std::endl;
		horizontalPadding(15);

		for (int(delimiter) = 0; delimiter < 62; delimiter++)
		{
			setColor(whiteOnBlack);
			std::cout << "_";
		}
	}
	std::cout << std::endl << std::endl;

	displayEdge();
	std::cout << std::endl;
}