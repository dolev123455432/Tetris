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
class Piece
{
	pieceType type;
	Point position [P_SIZE];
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
	void RotateAntiClockwise();
	void RotateClockwise();
	void MoveLeft();
	void MoveRight();
	void MoveDown();
	Point* GetPositions();
	void PrintShape();
private:
	void createI();
	void createJ();
	void createL();
	void createO();
	void createS();
	void createT();
	void createZ();
};