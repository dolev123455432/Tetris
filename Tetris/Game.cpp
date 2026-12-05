#include "Game.h"
#include "Console.h"
#include <conio.h>
#include <iostream>

Game::Game()
	: players{
		Player(1, Point(1, 1), Point(24, 2), KeyBindings{ 'a', 'd', 'w', 'q', 's', 'x' }),
		Player(2, Point(41, 1), Point(64, 2), KeyBindings{ 'j', 'l', 'i', 'u', 'k', 'm' })
	  },
	  garbageRng(std::random_device{}()) {}

MatchOutcome Game::determineOutcome(bool p1Lost, int p1Score, bool p2Lost, int p2Score) {
	if (!p1Lost && !p2Lost) {
		return MatchOutcome::Ongoing;
	}
	if (p1Lost && !p2Lost) {
		return MatchOutcome::Player2Wins;
	}
	if (!p1Lost && p2Lost) {
		return MatchOutcome::Player1Wins;
	}
	// Both topped out on the exact same game cycle: higher score wins, equal = TIE.
	if (p1Score > p2Score) {
		return MatchOutcome::Player1Wins;
	}
	if (p2Score > p1Score) {
		return MatchOutcome::Player2Wins;
	}
	return MatchOutcome::Tie;
}

char Game::readSingleKeyBlocking() {
	int ch = _getch();
	if (ch == 0 || ch == 0xE0) {
		// Consume extended key scan code so it isn't treated as a separate input.
		(void)_getch();
		return '\0';
	}
	return static_cast<char>(ch);
}

void Game::generateTwoDistinctGaps(int& gap1, int& gap2) {
	std::uniform_int_distribution<int> dist(0, BOARD_WIDTH - 1);
	gap1 = dist(garbageRng);
	do {
		gap2 = dist(garbageRng);
	} while (gap2 == gap1);
}

void Game::startNewGame() {
	sequence.reset();
	players[0].reset(sequence);
	players[1].reset(sequence);
	gravityTickCounter = 0;
	hasPausedGame = false;
}

void Game::drawMatchScreen() const {
	clearScreen();
	players[0].drawStaticUi(colorEnabled);
	players[1].drawStaticUi(colorEnabled);

	setTextColor(ConsoleConstants::COLOR_DEFAULT, colorEnabled);
	gotoxy(1, 23);
	std::cout << "P1: A/D Move  W/Q Rot  S Soft  X Hard | P2: J/L Move  I/U Rot  K Soft  M Hard";
	gotoxy(1, 24);
	std::cout << "[ESC] Pause";
	resetTextColor();

	players[0].drawDynamicUi(colorEnabled);
	players[1].drawDynamicUi(colorEnabled);
}

void Game::runMatchLoop() {
	players[0].invalidateUiCache();
	players[1].invalidateUiCache();
	drawMatchScreen();

	while (true) {
		bool lockedThisCycle[2] = { false, false };

		// 1. Drain all non-blocking keyboard inputs for this cycle.
		while (_kbhit()) {
			int raw = _getch();
			if (raw == 0 || raw == 0xE0) {
				(void)_getch();
				continue;
			}
			char key = static_cast<char>(raw);
			if (key == ConsoleConstants::ESC_KEY) {
				hasPausedGame = true;
				clearScreen();
				return;
			}

			for (int i = 0; i < 2; ++i) {
				if (lockedThisCycle[i] || players[i].hasLost()) {
					continue;
				}
				PlayerAction action = players[i].mapKey(key);
				if (action != PlayerAction::None) {
					bool locked = false;
					players[i].applyAction(action, locked);
					if (locked) {
						lockedThisCycle[i] = true;
					}
				}
			}
		}

		// 2. Apply periodic gravity drop.
		++gravityTickCounter;
		if (gravityTickCounter >= GRAVITY_INTERVAL_TICKS) {
			gravityTickCounter = 0;
			for (int i = 0; i < 2; ++i) {
				if (!lockedThisCycle[i] && !players[i].hasLost() && players[i].getBoard().getHasActivePiece()) {
					if (!players[i].getBoard().moveDown()) {
						lockedThisCycle[i] = true;
					}
				}
			}
		}

		// 3. Resolve locks, line clears, scores, outgoing garbage, and piece spawns.
		int pendingGarbageFor[2] = { 0, 0 };
		for (int i = 0; i < 2; ++i) {
			if (lockedThisCycle[i] && !players[i].hasLost()) {
				int garbageToSend = players[i].resolveLockAndScore();
				if (garbageToSend > 0) {
					pendingGarbageFor[1 - i] += garbageToSend;
				}
				players[i].spawnNextPiece(sequence);
			}
		}

		// 4. Apply incoming garbage lines to each opponent.
		for (int i = 0; i < 2; ++i) {
			if (pendingGarbageFor[i] > 0 && !players[i].hasLost()) {
				int gap1 = 0;
				int gap2 = 0;
				generateTwoDistinctGaps(gap1, gap2);
				players[i].receiveGarbage(pendingGarbageFor[i], gap1, gap2);
			}
		}

		// 5. Render updated boards & HUD.
		players[0].drawDynamicUi(colorEnabled);
		players[1].drawDynamicUi(colorEnabled);

		// 6. Check win / same-cycle tie-breaker.
		MatchOutcome outcome = determineOutcome(
			players[0].hasLost(), players[0].getScore(),
			players[1].hasLost(), players[1].getScore()
		);
		if (outcome != MatchOutcome::Ongoing) {
			hasPausedGame = false;
			showVictoryBanner(outcome);
			readSingleKeyBlocking();
			clearScreen();
			return;
		}

		Sleep(CYCLE_SLEEP_MS);
	}
}

void Game::drawMenu() const {
	clearScreen();
	setTextColor(ConsoleConstants::COLOR_I, colorEnabled);
	gotoxy(24, 3);
	std::cout << "===============================";
	gotoxy(24, 4);
	std::cout << "         TETRIS BATTLE         ";
	gotoxy(24, 5);
	std::cout << "===============================";

	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	int y = 8;
	gotoxy(22, y++);
	std::cout << "(1) Start a new game";
	if (hasPausedGame) {
		gotoxy(22, y++);
		std::cout << "(2) Continue a paused game";
	}
	gotoxy(22, y++);
	std::cout << "(3) Toggle Color Mode (Colors: " << (colorEnabled ? "ON" : "OFF") << ")";
	gotoxy(22, y++);
	std::cout << "(8) Present instructions and keys";
	gotoxy(22, y++);
	std::cout << "(9) EXIT";

	resetTextColor();
	gotoxy(22, y + 2);
	std::cout << "Select an option: ";
}

void Game::showInstructions() const {
	clearScreen();
	setTextColor(ConsoleConstants::COLOR_I, colorEnabled);
	gotoxy(20, 1);
	std::cout << "=== TETRIS BATTLE - INSTRUCTIONS & KEYS ===";

	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	gotoxy(4, 3);
	std::cout << "Goal: Outlast your opponent! Clearing 2+ lines sends garbage from below.";
	gotoxy(4, 4);
	std::cout << "Scoring: 1L=100  2L=300  3L=500  4L=800  | Hard Drop=+20  Soft Drop=0";
	gotoxy(4, 5);
	std::cout << "Garbage: 1L->0   2L->1   3L->2   4L->4   (top-out above row 20 loses)";

	gotoxy(4, 7);
	std::cout << "Action                    Left Player (P1)      Right Player (P2)";
	gotoxy(4, 8);
	std::cout << "------------------------------------------------------------------";
	gotoxy(4, 9);
	std::cout << "LEFT                      a / A                 j / J";
	gotoxy(4, 10);
	std::cout << "RIGHT                     d / D                 l / L";
	gotoxy(4, 11);
	std::cout << "ROTATE clockwise          w / W                 i / I";
	gotoxy(4, 12);
	std::cout << "ROTATE counterclockwise   q / Q                 u / U";
	gotoxy(4, 13);
	std::cout << "SOFT DROP (down 2 rows)   s / S                 k / K";
	gotoxy(4, 14);
	std::cout << "HARD DROP (instant lock)  x / X                 m / M";
	gotoxy(4, 15);
	std::cout << "PAUSE GAME                ESC                   ESC";

	gotoxy(4, 18);
	std::cout << "Tie-Break: If both top out on the same cycle, higher score wins.";

	resetTextColor();
	gotoxy(4, 21);
	std::cout << "Press any key to return to the main menu...";
	readSingleKeyBlocking();
}

void Game::showVictoryBanner(MatchOutcome outcome) const {
	const int bx = 17;
	const int by = 7;

	setTextColor(ConsoleConstants::COLOR_O, colorEnabled);
	gotoxy(bx, by);
	std::cout << "+--------------------------------------------+";
	for (int r = 1; r <= 7; ++r) {
		gotoxy(bx, by + r);
		std::cout << "|                                            |";
	}
	gotoxy(bx, by + 8);
	std::cout << "+--------------------------------------------+";

	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	gotoxy(bx + 15, by + 1);
	std::cout << "GAME OVER!";

	gotoxy(bx + 13, by + 3);
	switch (outcome) {
	case MatchOutcome::Player1Wins:
		std::cout << "PLAYER 1 WINS!";
		break;
	case MatchOutcome::Player2Wins:
		std::cout << "PLAYER 2 WINS!";
		break;
	case MatchOutcome::Tie:
		std::cout << "  IT'S A TIE! ";
		break;
	default:
		break;
	}

	gotoxy(bx + 4, by + 5);
	std::cout << "P1 Score: " << players[0].getScore() << "  |  P2 Score: " << players[1].getScore();

	setTextColor(ConsoleConstants::COLOR_DEFAULT, colorEnabled);
	gotoxy(bx + 5, by + 7);
	std::cout << "Press any key for main menu...";
	resetTextColor();
}

void Game::run() {
	initConsole80x25();

	bool running = true;
	while (running) {
		drawMenu();
		char choice = readSingleKeyBlocking();
		switch (choice) {
		case '1':
			startNewGame();
			runMatchLoop();
			break;
		case '2':
			if (hasPausedGame) {
				runMatchLoop();
			}
			break;
		case '3':
			colorEnabled = !colorEnabled;
			break;
		case '8':
			showInstructions();
			break;
		case '9':
			running = false;
			break;
		default:
			break;
		}
	}

	clearScreen();
}
