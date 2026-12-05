#pragma once
#include "Piece.h"
#include "NextPieces.h"
#include <array>
#define WIDTH 10
#define HEIGHT 20

class Board
{
	Point startingPosition; // The top-left corner of the board in console coordinates
	Piece curPiece; // The current piece that is falling
	nextPieces sequence; // The sequence of upcoming pieces
	std::array<std::array<Piece, WIDTH>, HEIGHT> grid; // 2D array board grid (dropped pieces)
public:
	Board(Point startingPosition) : startingPosition(startingPosition), curPiece(sequence.GetNextPiece()), grid {}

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
