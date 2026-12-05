#pragma once
#include "Piece.h"
#include <random>
#include <vector>

// Generates a shared 7-bag shuffled sequence of pieces so both players
// receive the exact same stream of Tetrominoes even as they advance independently.
class PieceSequence {
	std::vector<PieceType> history;
	std::mt19937 rng;

	void appendNextBag();

public:
	PieceSequence();
	explicit PieceSequence(unsigned int seed);

	PieceType getPieceAt(size_t index);
	void reset();
	void reset(unsigned int seed);
};
