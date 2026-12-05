#pragma once
#include "Piece.h"
#include "Point.h"
#include <array>

constexpr int BOARD_WIDTH = 10;
constexpr int BOARD_HEIGHT = 20;

struct Cell {
	bool occupied = false;
	unsigned short color = 7;

	bool operator==(const Cell& other) const {
		return occupied == other.occupied && color == other.color;
	}
	bool operator!=(const Cell& other) const {
		return !(*this == other);
	}
};

class Board {
	Point frameOrigin;
	Piece curPiece;
	bool hasActivePiece = false;
	std::array<std::array<Cell, BOARD_WIDTH>, BOARD_HEIGHT> grid{};

	// Render cache to avoid redundant gotoxy/cout writes and prevent console flicker.
	mutable std::array<std::array<Cell, BOARD_WIDTH>, BOARD_HEIGHT> lastRendered{};
	mutable bool renderCacheValid = false;

	bool isRowFull(int row) const;

public:
	Board() : frameOrigin(0, 0) {}
	explicit Board(Point frameOrigin) : frameOrigin(frameOrigin) {}

	void setFrameOrigin(Point origin) {
		frameOrigin = origin;
		renderCacheValid = false;
	}
	Point getFrameOrigin() const { return frameOrigin; }

	void clear();

	// Core Tetris logic (pure, console-independent for unit testing)
	bool isValidPosition(const Piece& candidate) const;
	bool spawnPiece(PieceType type);

	bool moveLeft();
	bool moveRight();
	bool moveDown();
	bool rotate(bool clockwise);
	int softDrop();
	bool hardDrop();

	void lockCurrentPiece();
	int clearFullLines();

	// Pushes only the locked grid upward by `count` rows, adding `count` garbage lines
	// with empty gaps at `gapCol1` and `gapCol2`. If the pushed grid overlaps curPiece,
	// lifts curPiece until clear. Returns false on top-out (loss).
	bool addGarbageLines(int count, int gapCol1, int gapCol2);

	bool getHasActivePiece() const { return hasActivePiece; }
	const Piece& getCurrentPiece() const { return curPiece; }
	const Cell& getCell(int row, int col) const { return grid[row][col]; }
	void setCell(int row, int col, bool occupied, unsigned short color = 7);

	// Console rendering
	void invalidateRenderCache() { renderCacheValid = false; }
	void drawFrame(bool colorEnabled) const;
	void render(bool colorEnabled) const;
};
