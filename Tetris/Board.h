#pragma once
#include "Piece.h"
#define WIDTH 10
#define HEIGHT 20

class Board
{
	Point startingPosition;
	Piece curPiece;
	Piece grid[WIDTH][HEIGHT];
public:
	bool CheckCollisionSide();
	bool CheckCollisionBottom();
	void ClearLine(int line);
	void AddPieceToGrid(Piece p);
	void SetCurrentPiece(Piece p);
	void PrintBoard();
	bool CheckGameOver();
};
