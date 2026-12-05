#include "Console.h"
#include <cstdlib>
#include <iostream>

void initConsole80x25() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	if (hOut == INVALID_HANDLE_VALUE) {
		return;
	}

	// Shrink window first so buffer resize succeeds even if current window is larger.
	SMALL_RECT minimalWindow{ 0, 0, 1, 1 };
	SetConsoleWindowInfo(hOut, TRUE, &minimalWindow);

	COORD bufferSize{
		static_cast<SHORT>(ConsoleConstants::SCREEN_WIDTH),
		static_cast<SHORT>(ConsoleConstants::SCREEN_HEIGHT)
	};
	SetConsoleScreenBufferSize(hOut, bufferSize);

	SMALL_RECT targetWindow{
		0,
		0,
		static_cast<SHORT>(ConsoleConstants::SCREEN_WIDTH - 1),
		static_cast<SHORT>(ConsoleConstants::SCREEN_HEIGHT - 1)
	};
	SetConsoleWindowInfo(hOut, TRUE, &targetWindow);

	hideCursor();
}

void gotoxy(int x, int y) {
	std::cout.flush();
	COORD coord{ static_cast<SHORT>(x), static_cast<SHORT>(y) };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
	CONSOLE_CURSOR_INFO cursorInfo{};
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleCursorInfo(hOut, &cursorInfo);
	cursorInfo.bVisible = FALSE;
	SetConsoleCursorInfo(hOut, &cursorInfo);
}

void clearScreen() {
	std::system("cls");
	hideCursor();
}

void setTextColor(WORD color, bool colorEnabled) {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hOut, colorEnabled ? color : ConsoleConstants::COLOR_DEFAULT);
}

void resetTextColor() {
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hOut, ConsoleConstants::COLOR_DEFAULT);
}
