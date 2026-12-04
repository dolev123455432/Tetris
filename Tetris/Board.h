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
	Board(Point startingPosition) : startingPosition(startingPosition) {}

	void DrawPiece(const Piece& piece);
	bool CheckCollisionSide();
	bool CheckCollisionBottom();
	void ClearLine(int line);
	void AddPieceToGrid(pieceType pt);
	void SetCurrentPiece(pieceType pt);
	void PrintBoard();
	bool CheckGameOver();
	void DrawPiece(const Piece& piece, char overrideChar) const;
};
