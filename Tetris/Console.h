#pragma once
#include <Windows.h>

namespace ConsoleConstants {
	constexpr int SCREEN_WIDTH = 80;
	constexpr int SCREEN_HEIGHT = 25;
	constexpr int ESC_KEY = 27;

	constexpr WORD COLOR_DEFAULT = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; // 7 (light gray/white)
	constexpr WORD COLOR_BRIGHT_WHITE = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY; // 15
	constexpr WORD COLOR_GARBAGE = FOREGROUND_INTENSITY; // 8 (dark gray)

	constexpr WORD COLOR_I = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY; // Cyan
	constexpr WORD COLOR_O = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;  // Yellow
	constexpr WORD COLOR_T = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;   // Magenta
	constexpr WORD COLOR_S = FOREGROUND_GREEN | FOREGROUND_INTENSITY;                   // Green
	constexpr WORD COLOR_Z = FOREGROUND_RED | FOREGROUND_INTENSITY;                     // Red
	constexpr WORD COLOR_J = FOREGROUND_BLUE | FOREGROUND_INTENSITY;                    // Blue
	constexpr WORD COLOR_L = FOREGROUND_RED | FOREGROUND_GREEN;                         // Orange/Brown
}

void initConsole80x25();
void gotoxy(int x, int y);
void hideCursor();
void clearScreen();
void setTextColor(WORD color, bool colorEnabled);
void resetTextColor();
