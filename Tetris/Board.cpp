#include "Board.h"
#include "Console.h"
#include <iostream>

void Board::clear() {
	for (auto& row : grid) {
		row.fill(Cell{});
	}
	hasActivePiece = false;
	renderCacheValid = false;
}

bool Board::isValidPosition(const Piece& candidate) const {
	const auto coords = candidate.getBoardCoordinates();
	for (const Point& pt : coords) {
		int x = pt.getX();
		int y = pt.getY();
		if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
			return false;
		}
		if (grid[y][x].occupied) {
			return false;
		}
	}
	return true;
}

bool Board::spawnPiece(PieceType type) {
	Piece candidate(type, Point(4, 0));
	int spawnY = -candidate.getMinRelativeY();
	candidate.setPosition(Point(4, spawnY));

	curPiece = candidate;
	hasActivePiece = true;
	return isValidPosition(curPiece);
}

bool Board::moveLeft() {
	if (!hasActivePiece) {
		return false;
	}
	Piece candidate = curPiece;
	candidate.moveBy(-1, 0);
	if (!isValidPosition(candidate)) {
		return false;
	}
	curPiece = candidate;
	return true;
}

bool Board::moveRight() {
	if (!hasActivePiece) {
		return false;
	}
	Piece candidate = curPiece;
	candidate.moveBy(1, 0);
	if (!isValidPosition(candidate)) {
		return false;
	}
	curPiece = candidate;
	return true;
}

bool Board::moveDown() {
	if (!hasActivePiece) {
		return false;
	}
	Piece candidate = curPiece;
	candidate.moveBy(0, 1);
	if (!isValidPosition(candidate)) {
		return false;
	}
	curPiece = candidate;
	return true;
}

bool Board::rotate(bool clockwise) {
	if (!hasActivePiece) {
		return false;
	}
	Piece candidate = curPiece.rotatedCopy(clockwise);
	if (!isValidPosition(candidate)) {
		return false;
	}
	curPiece = candidate;
	return true;
}

int Board::softDrop() {
	int moved = 0;
	for (int i = 0; i < 2; ++i) {
		if (!moveDown()) {
			break;
		}
		++moved;
	}
	return moved;
}

bool Board::hardDrop() {
	if (!hasActivePiece) {
		return false;
	}
	while (moveDown()) {
	}
	lockCurrentPiece();
	return true;
}

void Board::lockCurrentPiece() {
	if (!hasActivePiece) {
		return;
	}
	const unsigned short color = Piece::getColorForType(curPiece.getType());
	const auto coords = curPiece.getBoardCoordinates();
	for (const Point& pt : coords) {
		int x = pt.getX();
		int y = pt.getY();
		if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
			grid[y][x] = Cell{ true, color };
		}
	}
	hasActivePiece = false;
}

bool Board::isRowFull(int row) const {
	for (int c = 0; c < BOARD_WIDTH; ++c) {
		if (!grid[row][c].occupied) {
			return false;
		}
	}
	return true;
}

int Board::clearFullLines() {
	int cleared = 0;
	int writeRow = BOARD_HEIGHT - 1;

	for (int readRow = BOARD_HEIGHT - 1; readRow >= 0; --readRow) {
		if (isRowFull(readRow)) {
			++cleared;
		}
		else {
			if (writeRow != readRow) {
				grid[writeRow] = grid[readRow];
			}
			--writeRow;
		}
	}

	for (int row = 0; row <= writeRow; ++row) {
		grid[row].fill(Cell{});
	}

	return cleared;
}

bool Board::addGarbageLines(int count, int gapCol1, int gapCol2) {
	if (count <= 0) {
		return true;
	}
	if (count > BOARD_HEIGHT) {
		return false;
	}

	// Top-out check: any occupied cell in the top `count` rows gets pushed above row 20.
	for (int r = 0; r < count; ++r) {
		for (int c = 0; c < BOARD_WIDTH; ++c) {
			if (grid[r][c].occupied) {
				return false;
			}
		}
	}

	// Push only the locked grid upward by `count` rows.
	for (int r = 0; r < BOARD_HEIGHT - count; ++r) {
		grid[r] = grid[r + count];
	}

	// Fill bottom `count` rows with 8 solid blocks and 2 shared gap columns.
	for (int r = BOARD_HEIGHT - count; r < BOARD_HEIGHT; ++r) {
		for (int c = 0; c < BOARD_WIDTH; ++c) {
			if (c == gapCol1 || c == gapCol2) {
				grid[r][c] = Cell{ false, ConsoleConstants::COLOR_DEFAULT };
			}
			else {
				grid[r][c] = Cell{ true, ConsoleConstants::COLOR_GARBAGE };
			}
		}
	}

	// Trigger collision check with curPiece: lift curPiece until clear or topped out.
	if (hasActivePiece) {
		while (!isValidPosition(curPiece)) {
			curPiece.moveBy(0, -1);
			const auto coords = curPiece.getBoardCoordinates();
			for (const Point& pt : coords) {
				if (pt.getY() < 0) {
					return false;
				}
			}
		}
	}

	return true;
}

void Board::setCell(int row, int col, bool occupied, unsigned short color) {
	if (row >= 0 && row < BOARD_HEIGHT && col >= 0 && col < BOARD_WIDTH) {
		grid[row][col] = Cell{ occupied, color };
	}
}

void Board::drawFrame(bool colorEnabled) const {
	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	const int fx = frameOrigin.getX();
	const int fy = frameOrigin.getY();

	// Top border
	gotoxy(fx, fy);
	std::cout << '+';
	for (int i = 0; i < BOARD_WIDTH * 2; ++i) {
		std::cout << '-';
	}
	std::cout << '+';

	// Side borders
	for (int row = 0; row < BOARD_HEIGHT; ++row) {
		gotoxy(fx, fy + 1 + row);
		std::cout << '|';
		gotoxy(fx + 1 + BOARD_WIDTH * 2, fy + 1 + row);
		std::cout << '|';
	}

	// Bottom border
	gotoxy(fx, fy + 1 + BOARD_HEIGHT);
	std::cout << '+';
	for (int i = 0; i < BOARD_WIDTH * 2; ++i) {
		std::cout << '-';
	}
	std::cout << '+';

	resetTextColor();
	renderCacheValid = false;
}

void Board::render(bool colorEnabled) const {
	// Compose current frame (locked grid + active piece overlay)
	std::array<std::array<Cell, BOARD_WIDTH>, BOARD_HEIGHT> composite = grid;
	if (hasActivePiece) {
		const unsigned short pieceColor = Piece::getColorForType(curPiece.getType());
		const auto coords = curPiece.getBoardCoordinates();
		for (const Point& pt : coords) {
			int x = pt.getX();
			int y = pt.getY();
			if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
				composite[y][x] = Cell{ true, pieceColor };
			}
		}
	}

	const int startX = frameOrigin.getX() + 1;
	const int startY = frameOrigin.getY() + 1;

	for (int r = 0; r < BOARD_HEIGHT; ++r) {
		for (int c = 0; c < BOARD_WIDTH; ++c) {
			if (renderCacheValid && composite[r][c] == lastRendered[r][c]) {
				continue;
			}
			gotoxy(startX + c * 2, startY + r);
			if (composite[r][c].occupied) {
				setTextColor(composite[r][c].color, colorEnabled);
				std::cout << "[]";
			}
			else {
				resetTextColor();
				std::cout << "  ";
			}
			lastRendered[r][c] = composite[r][c];
		}
	}

	resetTextColor();
	renderCacheValid = true;
}
