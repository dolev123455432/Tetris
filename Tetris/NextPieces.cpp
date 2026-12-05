#include "NextPieces.h"
#include <algorithm>
#include <array>

PieceSequence::PieceSequence()
	: rng(std::random_device{}()) {}

PieceSequence::PieceSequence(unsigned int seed)
	: rng(seed) {}

void PieceSequence::appendNextBag() {
	std::array<PieceType, 7> bag = {
		PieceType::I,
		PieceType::J,
		PieceType::L,
		PieceType::O,
		PieceType::S,
		PieceType::T,
		PieceType::Z
	};
	std::shuffle(bag.begin(), bag.end(), rng);
	history.insert(history.end(), bag.begin(), bag.end());
}

PieceType PieceSequence::getPieceAt(size_t index) {
	while (history.size() <= index) {
		appendNextBag();
	}
	return history[index];
}

void PieceSequence::reset() {
	history.clear();
	rng.seed(std::random_device{}());
}

void PieceSequence::reset(unsigned int seed) {
	history.clear();
	rng.seed(seed);
}
