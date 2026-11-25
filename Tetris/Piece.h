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
	void RotateAntiClockwise();
	void RotateClockwise();
	void MoveLeft();
	void MoveRight();
	void MoveDown();
	Point* GetPositions();
	void PrintShape();
};