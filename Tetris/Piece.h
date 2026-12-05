#pragma once
#include "Point.h"
#include <array>

constexpr int PIECE_BLOCK_COUNT = 4;

enum class PieceType {
	I = 0,
	J,
	L,
	O,
	S,
	T,
	Z
};

class Piece {
	PieceType type;
	Point position;
	std::array<Point, PIECE_BLOCK_COUNT> blocks;

	void initBlocksForType(PieceType t);

public:
	Piece() : Piece(PieceType::I, Point(0, 0)) {}
	Piece(PieceType t, Point pos);

	PieceType getType() const { return type; }
	Point getPosition() const { return position; }
	void setPosition(Point pos) { position = pos; }

	const std::array<Point, PIECE_BLOCK_COUNT>& getBlocks() const { return blocks; }
	std::array<Point, PIECE_BLOCK_COUNT> getBoardCoordinates() const;

	// Returns minimum relative Y so callers can spawn pieces flush with row 0.
	int getMinRelativeY() const;

	void moveBy(int dx, int dy);
	void rotateClockwise();
	void rotateCounterClockwise();
	Piece rotatedCopy(bool clockwise) const;

	static unsigned short getColorForType(PieceType t);
};
