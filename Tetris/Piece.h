#pragma once
#include "Point.h"
#define P_SIZE 4

enum pieceType
{
	I = 'I',
	J = 'J',
	L = 'L',
	O = 'O',
	S = 'S',
	T = 'T',
	Z = 'Z'
};

// Class representing a Tetris piece
// position is the pivot point of each piece, 
// and blocks[] is an array of 4 points representing the blocks of the piece relative to the pivot point
class Piece
{
	pieceType type;
	Point position;
	Point blocks[P_SIZE];
public:
	Piece() : Piece(I, Point(0, 0)) {}
	Piece(pieceType t, Point pos) : type(t), position{ pos } {
		switch (t)
		{
		case I:
			createI();
			break;
		case J:
			createJ();
			break;
		case L:
			createL();
			break;
		case O:
			createO();
			break;
		case S:
			createS();
			break;
		case T:
			createT();
			break;
		case Z:
			createZ();
			break;
		}
	}
	Point GetPosition() const { return position; }
	//Returns the actual coordinates (not relative to pivot point)
	void GetBoardCoordinates(Point outCoords[P_SIZE]) const;
	void RotateCounterClockwise();
	void RotateClockwise();
	void MoveLeft();
	void MoveRight();
	void MoveDown(int jumpAmount);
	// Returns a copy of the blocks of the piece after rotation without modifying the original piece
	void GetRotatedBlocksCopy(Piece p, bool clockwise, Point outBlocks[4]) const;
	const Point* GetBlocks() const { return blocks; }
private:
	void createI();
	void createJ();
	void createL();
	void createO();
	void createS();
	void createT();
	void createZ();
};