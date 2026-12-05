#pragma once
#include "Board.h"
#include "NextPieces.h"
#include "Piece.h"
#include <string>

struct KeyBindings {
	char left;
	char right;
	char rotateCW;
	char rotateCCW;
	char softDrop;
	char hardDrop;
};

enum class PlayerAction {
	None,
	Left,
	Right,
	RotateCW,
	RotateCCW,
	SoftDrop,
	HardDrop
};

class Player {
	int playerNumber;
	Board board;
	size_t sequenceIndex = 0;
	PieceType nextPieceType = PieceType::I;
	int score = 0;
	int linesCleared = 0;
	bool lost = false;
	KeyBindings keys;
	Point hudOrigin;

	// Track last drawn HUD state to avoid flickering
	mutable int lastDrawnScore = -1;
	mutable int lastDrawnLines = -1;
	mutable PieceType lastDrawnNext = PieceType::I;
	mutable bool hudCacheValid = false;

public:
	static constexpr int HARD_DROP_POINTS = 20;

	Player(int number, Point frameOrigin, Point hudOrigin, KeyBindings bindings);

	void reset(PieceSequence& sequence);
	PlayerAction mapKey(char key) const;

	// Performs a movement/drop action. Sets `pieceLocked` true when hard drop locks immediately.
	void applyAction(PlayerAction action, bool& pieceLocked);

	// Locks curPiece, clears full lines, updates score/linesCleared, and returns garbage lines to send.
	int resolveLockAndScore();
	bool spawnNextPiece(PieceSequence& sequence);
	bool receiveGarbage(int count, int gapCol1, int gapCol2);

	int getPlayerNumber() const { return playerNumber; }
	int getScore() const { return score; }
	int getLinesCleared() const { return linesCleared; }
	bool hasLost() const { return lost; }
	void markLost() { lost = true; }
	PieceType getNextPieceType() const { return nextPieceType; }
	Board& getBoard() { return board; }
	const Board& getBoard() const { return board; }

	void invalidateUiCache();
	void drawStaticUi(bool colorEnabled) const;
	void drawDynamicUi(bool colorEnabled) const;

	static int pointsForClearedLines(int lines);
	static int garbageForClearedLines(int lines);
};
