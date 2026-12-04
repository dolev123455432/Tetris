#include "Board.h"

int main()
{
	Board board(Point(0, 0));
	const Piece pieces[] = {
		Piece(I, Point(2, 2)),
		Piece(J, Point(7, 2)),
		Piece(L, Point(2, 6)),
		Piece(O, Point(7, 6)),
		Piece(Z, Point(2, 10)),
		Piece(T, Point(7, 10)),
		Piece(Z, Point(14, 2))
	};

	for (const Piece& piece : pieces)
	{
		board.DrawPiece(piece, '#');
	}

	return 0;
}
