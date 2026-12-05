#pragma once
#include <vector>
#include "Piece.h"

class nextPieces
{
	std::vector<pieceType> nextPieces;

public:
	//AI slop needs to be checked
	Piece GetNextPiece() {
		if (nextPieces.empty()) {
			// If the vector is empty, generate a new random piece
			pieceType newPieceType = static_cast<pieceType>('I' + rand() % 7); // Randomly select a piece type
			nextPieces.push_back(newPieceType);
		}
		pieceType nextPieceType = nextPieces.front();
		nextPieces.erase(nextPieces.begin()); // Remove the first element
		return Piece(nextPieceType, Point(0, 0)); // Return a new Piece object with the selected type
	}

};