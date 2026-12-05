#pragma once
#include "NextPieces.h"
#include "Player.h"
#include <array>
#include <random>

enum class MatchOutcome {
	Ongoing,
	Player1Wins,
	Player2Wins,
	Tie
};

class Game {
	std::array<Player, 2> players;
	PieceSequence sequence;
	std::mt19937 garbageRng;

	bool colorEnabled = true;
	bool hasPausedGame = false;
	int gravityTickCounter = 0;

	static constexpr int CYCLE_SLEEP_MS = 40;
	static constexpr int GRAVITY_INTERVAL_TICKS = 12; // ~480 ms per gravity step

	void startNewGame();
	void runMatchLoop();
	void drawMatchScreen() const;
	void drawMenu() const;
	void showInstructions() const;
	void showVictoryBanner(MatchOutcome outcome) const;
	void generateTwoDistinctGaps(int& gap1, int& gap2);
	static char readSingleKeyBlocking();

public:
	Game();

	void run();

	static MatchOutcome determineOutcome(bool p1Lost, int p1Score, bool p2Lost, int p2Score);
};
