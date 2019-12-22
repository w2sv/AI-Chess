#include "pch.h"
#include "Window.h"

#include "pch.h"
#include "Window.h"

Window::Window()
{
	HWND console = GetConsoleWindow();
	RECT r;
	GetWindowRect(console, &r);     //stores the consoles current dimensions
	MoveWindow(console, r.left, r.top, 800, 800, TRUE);     // actual resizing
}

void Window::clear()
{
	COORD topLeft = { 0, 0 };
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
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
	board.display();
}
