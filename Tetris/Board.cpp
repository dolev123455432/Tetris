#include "Board.h"
#include "Console.h"
#include <iostream>

void Board::DrawPiece(const Piece& piece, char overrideChar) const {
    Point coords[4];
    piece.GetBoardCoordinates(coords);

    for (int i = 0; i < 4; ++i) {
        int x = coords[i].getX();
        int y = coords[i].getY();

        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            gotoxy(startingPosition.getX() + x, startingPosition.getY() + y);
            std::cout << '#';
        }
    }
}
