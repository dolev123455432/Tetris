#pragma once
#include "Board.h"
#include "Piece.h"
class Player
{
	int score;
	Board board;
	Piece nextPiece;

public:
	Player(Point startingPosition);

	void AddScore(int points);
	void SetNextPiece(Piece piece);
	void PrintNextPiece();
	void MoveDown();
	void PrintPlayerBoard();
};