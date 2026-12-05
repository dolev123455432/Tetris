#include <iostream>
#include "Piece.h"  

void Piece::createI()
{
	blocks[0] = Point(-1, 0);
	blocks[1] = Point(0, 0);
	blocks[2] = Point(1, 0);
	blocks[3] = Point(2, 0);
}

void Piece::createJ()
{
	blocks[0] = Point(0, -1);
	blocks[1] = Point(0, 0);
	blocks[2] = Point(0, 1);
	blocks[3] = Point(-1, 1);
}

void Piece::createL()
{
	blocks[0] = Point(0, -1);
	blocks[1] = Point(0, 0);
	blocks[2] = Point(0, 1);
	blocks[3] = Point(1, 1);
}

void Piece::createO()
{
	blocks[0] = Point(0, 0);
	blocks[1] = Point(1, 0);
	blocks[2] = Point(0, 1);
	blocks[3] = Point(1, 1);
}

void Piece::createS()
{
	blocks[0] = Point(0, 0);
	blocks[1] = Point(0, -1);
	blocks[2] = Point(-1, 0);
	blocks[3] = Point(1, -1);
}

void Piece::createT()
{
	blocks[0] = Point(0, 0);
	blocks[1] = Point(1, 0);
	blocks[2] = Point(-1, 0);
	blocks[3] = Point(0, 1);
}

void Piece::createZ()
{
	blocks[0] = Point(0, 0);
	blocks[1] = Point(1, 0);
	blocks[2] = Point(0, -1);
	blocks[3] = Point(-1, -1);
}

void Piece::GetBoardCoordinates(Point outCoords[4]) const 
{
	for (int i = 0; i < P_SIZE; ++i) {
		int boardX = position.getX() + blocks[i].getX();
		int boardY = position.getY() + blocks[i].getY();
		outCoords[i] = Point(boardX, boardY);
	}
}

void Piece::MoveLeft() 
{
	position.setX(position.getX() - 1);
}

void Piece::MoveRight() 
{
	position.setX(position.getX() + 1);
}

void Piece::MoveDown(int jumpAmount) 
{
	position.setY(position.getY() + jumpAmount);
}

void Piece::RotateClockwise()
{
	if (type == O) return; // O piece does not rotate
	for (int i = 0; i < P_SIZE; ++i) {
		int x = blocks[i].getX();
		int y = blocks[i].getY();
		blocks[i].setX(-y);
		blocks[i].setY(x);
	}
}

void Piece::RotateCounterClockwise()
{
	if (type == O) return; // O piece does not rotate
	for (int i = 0; i < P_SIZE; ++i) {
		int x = blocks[i].getX();
		int y = blocks[i].getY();
		blocks[i].setX(y);
		blocks[i].setY(-x);
	}
}

// Returns a copy of the blocks of the piece after rotation without modifying the original piece
// Purpose: Implementing (Try rotation ? Rotate : Don't rotate) logic
void Piece::GetRotatedBlocksCopy(Piece p, bool clockwise, Point outBlocks[4]) const
{
	// 1. p is passed by value (already a copy), so spin it directly
	if (clockwise) {
		p.RotateClockwise();
	}
	else {
		p.RotateCounterClockwise();
	}

	// 2. Copy p's rotated blocks into the caller's C-style array
	const Point* rotatedPtr = p.GetBlocks();
	for (int i = 0; i < 4; ++i) {
		outBlocks[i] = rotatedPtr[i];
	}
}