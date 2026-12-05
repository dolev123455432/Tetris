#include "Piece.h"
#include "Console.h"
#include <algorithm>

Piece::Piece(PieceType t, Point pos) : type(t), position(pos) {
	initBlocksForType(t);
}

void Piece::initBlocksForType(PieceType t) {
	switch (t) {
	case PieceType::I:
		blocks = { Point(-1, 0), Point(0, 0), Point(1, 0), Point(2, 0) };
		break;
	case PieceType::J:
		blocks = { Point(0, -1), Point(0, 0), Point(0, 1), Point(-1, 1) };
		break;
	case PieceType::L:
		blocks = { Point(0, -1), Point(0, 0), Point(0, 1), Point(1, 1) };
		break;
	case PieceType::O:
		blocks = { Point(0, 0), Point(1, 0), Point(0, 1), Point(1, 1) };
		break;
	case PieceType::S:
		blocks = { Point(0, 0), Point(0, -1), Point(-1, 0), Point(1, -1) };
		break;
	case PieceType::T:
		blocks = { Point(0, 0), Point(1, 0), Point(-1, 0), Point(0, 1) };
		break;
	case PieceType::Z:
		blocks = { Point(0, 0), Point(1, 0), Point(0, -1), Point(-1, -1) };
		break;
	}
}

std::array<Point, PIECE_BLOCK_COUNT> Piece::getBoardCoordinates() const {
	std::array<Point, PIECE_BLOCK_COUNT> coords;
	for (int i = 0; i < PIECE_BLOCK_COUNT; ++i) {
		coords[i] = Point(position.getX() + blocks[i].getX(),
		                  position.getY() + blocks[i].getY());
	}
	return coords;
}

int Piece::getMinRelativeY() const {
	int minY = blocks[0].getY();
	for (int i = 1; i < PIECE_BLOCK_COUNT; ++i) {
		minY = (std::min)(minY, blocks[i].getY());
	}
	return minY;
}

void Piece::moveBy(int dx, int dy) {
	position.setX(position.getX() + dx);
	position.setY(position.getY() + dy);
}

void Piece::rotateClockwise() {
	if (type == PieceType::O) {
		return;
	}
	for (Point& b : blocks) {
		int x = b.getX();
		int y = b.getY();
		b.setX(-y);
		b.setY(x);
	}
}

void Piece::rotateCounterClockwise() {
	if (type == PieceType::O) {
		return;
	}
	for (Point& b : blocks) {
		int x = b.getX();
		int y = b.getY();
		b.setX(y);
		b.setY(-x);
	}
}

Piece Piece::rotatedCopy(bool clockwise) const {
	Piece copy(*this);
	if (clockwise) {
		copy.rotateClockwise();
	}
	else {
		copy.rotateCounterClockwise();
	}
	return copy;
}

unsigned short Piece::getColorForType(PieceType t) {
	switch (t) {
	case PieceType::I: return ConsoleConstants::COLOR_I;
	case PieceType::O: return ConsoleConstants::COLOR_O;
	case PieceType::T: return ConsoleConstants::COLOR_T;
	case PieceType::S: return ConsoleConstants::COLOR_S;
	case PieceType::Z: return ConsoleConstants::COLOR_Z;
	case PieceType::J: return ConsoleConstants::COLOR_J;
	case PieceType::L: return ConsoleConstants::COLOR_L;
	default:           return ConsoleConstants::COLOR_DEFAULT;
	}
}
