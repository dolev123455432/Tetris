#include "Player.h"
#include "Console.h"
#include <cctype>
#include <iostream>

Player::Player(int number, Point frameOrigin, Point hudOrigin, KeyBindings bindings)
	: playerNumber(number),
	  board(frameOrigin),
	  keys(bindings),
	  hudOrigin(hudOrigin) {}

int Player::pointsForClearedLines(int lines) {
	switch (lines) {
	case 1: return 100;
	case 2: return 300;
	case 3: return 500;
	case 4: return 800;
	default: return 0;
	}
}

int Player::garbageForClearedLines(int lines) {
	switch (lines) {
	case 2: return 1;
	case 3: return 2;
	case 4: return 4;
	default: return 0;
	}
}

void Player::reset(PieceSequence& sequence) {
	board.clear();
	score = 0;
	linesCleared = 0;
	lost = false;
	sequenceIndex = 0;
	hudCacheValid = false;

	PieceType first = sequence.getPieceAt(sequenceIndex++);
	nextPieceType = sequence.getPieceAt(sequenceIndex++);
	if (!board.spawnPiece(first)) {
		lost = true;
	}
}

PlayerAction Player::mapKey(char key) const {
	char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
	if (lower == keys.left) return PlayerAction::Left;
	if (lower == keys.right) return PlayerAction::Right;
	if (lower == keys.rotateCW) return PlayerAction::RotateCW;
	if (lower == keys.rotateCCW) return PlayerAction::RotateCCW;
	if (lower == keys.softDrop) return PlayerAction::SoftDrop;
	if (lower == keys.hardDrop) return PlayerAction::HardDrop;
	return PlayerAction::None;
}

void Player::applyAction(PlayerAction action, bool& pieceLocked) {
	pieceLocked = false;
	if (lost) {
		return;
	}

	switch (action) {
	case PlayerAction::Left:
		board.moveLeft();
		break;
	case PlayerAction::Right:
		board.moveRight();
		break;
	case PlayerAction::RotateCW:
		board.rotate(true);
		break;
	case PlayerAction::RotateCCW:
		board.rotate(false);
		break;
	case PlayerAction::SoftDrop:
		board.softDrop(); // 0 points for soft drop
		break;
	case PlayerAction::HardDrop:
		if (board.hardDrop()) {
			score += HARD_DROP_POINTS;
			pieceLocked = true;
		}
		break;
	case PlayerAction::None:
		break;
	}
}

int Player::resolveLockAndScore() {
	if (board.getHasActivePiece()) {
		board.lockCurrentPiece();
	}
	int cleared = board.clearFullLines();
	if (cleared > 0) {
		linesCleared += cleared;
		score += pointsForClearedLines(cleared);
	}
	return garbageForClearedLines(cleared);
}

bool Player::spawnNextPiece(PieceSequence& sequence) {
	if (lost) {
		return false;
	}
	PieceType toSpawn = nextPieceType;
	nextPieceType = sequence.getPieceAt(sequenceIndex++);
	if (!board.spawnPiece(toSpawn)) {
		lost = true;
		return false;
	}
	return true;
}

bool Player::receiveGarbage(int count, int gapCol1, int gapCol2) {
	if (lost || count <= 0) {
		return !lost;
	}
	if (!board.addGarbageLines(count, gapCol1, gapCol2)) {
		lost = true;
		return false;
	}
	return true;
}

void Player::invalidateUiCache() {
	board.invalidateRenderCache();
	hudCacheValid = false;
}

void Player::drawStaticUi(bool colorEnabled) const {
	// Player label above board
	const Point frame = board.getFrameOrigin();
	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	gotoxy(frame.getX(), 0);
	std::cout << "Player " << playerNumber;

	board.drawFrame(colorEnabled);

	// Next Piece box (12 cols wide x 6 rows tall: interior 10x4 = 5x4 cells)
	const int hx = hudOrigin.getX();
	const int hy = hudOrigin.getY();
	setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
	gotoxy(hx, hy);
	std::cout << "NEXT:";

	gotoxy(hx, hy + 1);
	std::cout << "+----------+";
	for (int r = 0; r < 4; ++r) {
		gotoxy(hx, hy + 2 + r);
		std::cout << "|          |";
	}
	gotoxy(hx, hy + 6);
	std::cout << "+----------+";

	gotoxy(hx, hy + 8);
	std::cout << "SCORE:";
	gotoxy(hx, hy + 11);
	std::cout << "LINES:";

	resetTextColor();
	hudCacheValid = false;
}

void Player::drawDynamicUi(bool colorEnabled) const {
	board.render(colorEnabled);

	const int hx = hudOrigin.getX();
	const int hy = hudOrigin.getY();

	if (!hudCacheValid || nextPieceType != lastDrawnNext) {
		// Clear interior of Next box (4 rows x 10 spaces)
		resetTextColor();
		for (int r = 0; r < 4; ++r) {
			gotoxy(hx + 1, hy + 2 + r);
			std::cout << "          ";
		}

		// Render preview centered in the 5x4 cell preview box
		Piece preview(nextPieceType, Point(0, 0));
		const auto& blocks = preview.getBlocks();
		int minX = blocks[0].getX();
		int minY = blocks[0].getY();
		for (const Point& b : blocks) {
			if (b.getX() < minX) minX = b.getX();
			if (b.getY() < minY) minY = b.getY();
		}

		setTextColor(Piece::getColorForType(nextPieceType), colorEnabled);
		for (const Point& b : blocks) {
			int cellX = b.getX() - minX;
			int cellY = b.getY() - minY;
			// Shift right by 1 cell if piece is narrower than 4 cells for balanced centering
			int offsetX = (nextPieceType == PieceType::I) ? 0 : 1;
			int offsetY = 1;
			if (nextPieceType == PieceType::J || nextPieceType == PieceType::L) {
				offsetY = 0;
			}
			gotoxy(hx + 1 + (cellX + offsetX) * 2, hy + 2 + cellY + offsetY);
			std::cout << "[]";
		}
		resetTextColor();
		lastDrawnNext = nextPieceType;
	}

	if (!hudCacheValid || score != lastDrawnScore) {
		setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
		gotoxy(hx, hy + 9);
		std::cout << score << "      ";
		lastDrawnScore = score;
	}

	if (!hudCacheValid || linesCleared != lastDrawnLines) {
		setTextColor(ConsoleConstants::COLOR_BRIGHT_WHITE, colorEnabled);
		gotoxy(hx, hy + 12);
		std::cout << linesCleared << "      ";
		lastDrawnLines = linesCleared;
	}

	resetTextColor();
	hudCacheValid = true;
}
