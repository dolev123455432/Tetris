#include "gtest/gtest.h"
#include "Board.h"
#include "Game.h"
#include "NextPieces.h"
#include "Piece.h"
#include "Player.h"
#include <set>

TEST(RotationTest, ClockwiseCounterClockwiseAndOInvariance) {
	Piece tPiece(PieceType::T, Point(4, 5));
	const auto initial = tPiece.getBoardCoordinates();

	tPiece.rotateClockwise();
	const auto afterCW = tPiece.getBoardCoordinates();
	EXPECT_NE(initial, afterCW);

	tPiece.rotateCounterClockwise();
	const auto backToStart = tPiece.getBoardCoordinates();
	EXPECT_EQ(initial, backToStart);

	// O piece must remain unchanged after rotation.
	Piece oPiece(PieceType::O, Point(4, 5));
	const auto oBefore = oPiece.getBoardCoordinates();
	oPiece.rotateClockwise();
	EXPECT_EQ(oBefore, oPiece.getBoardCoordinates());
	oPiece.rotateCounterClockwise();
	EXPECT_EQ(oBefore, oPiece.getBoardCoordinates());
}

TEST(RotationTest, BoardBlocksRotationAtWallAndOccupiedCells) {
	Board board;
	ASSERT_TRUE(board.spawnPiece(PieceType::I));
	// Move horizontal I piece flush against top row (y = 0); rotating CW puts a block at y = -1 -> blocked.
	EXPECT_FALSE(board.rotate(true));

	// Move down so rotation is valid vertically, then push against right wall and block with cell.
	ASSERT_TRUE(board.moveDown());
	ASSERT_TRUE(board.rotate(true)); // Now vertical at x = 4, y in [0..3]
	while (board.moveRight()) {}      // At right wall x = 9

	// Rotating back horizontally at x = 9 would extend out of bounds -> blocked.
	EXPECT_FALSE(board.rotate(false));

	// Move left to x = 4 and place an obstacle at (5, 1) to block horizontal rotation.
	while (board.getCurrentPiece().getPosition().getX() > 4) {
		ASSERT_TRUE(board.moveLeft());
	}
	board.setCell(1, 5, true);
	EXPECT_FALSE(board.rotate(false));
}

TEST(LineClearAndScoreTest, ClearsMultipleLinesDropsUpperRowsAndScoresCorrectly) {
	Board board;
	// Fill bottom 4 rows (rows 16..19), and put a marker block at (row 15, col 3).
	for (int r = 16; r < BOARD_HEIGHT; ++r) {
		for (int c = 0; c < BOARD_WIDTH; ++c) {
			board.setCell(r, c, true, 10);
		}
	}
	board.setCell(15, 3, true, 12);

	int cleared = board.clearFullLines();
	EXPECT_EQ(cleared, 4);

	// Marker block from row 15 should drop intact to row 19.
	EXPECT_TRUE(board.getCell(19, 3).occupied);
	EXPECT_EQ(board.getCell(19, 3).color, 12);
	EXPECT_FALSE(board.getCell(15, 3).occupied);

	// Verify official scoring table.
	EXPECT_EQ(Player::pointsForClearedLines(1), 100);
	EXPECT_EQ(Player::pointsForClearedLines(2), 300);
	EXPECT_EQ(Player::pointsForClearedLines(3), 500);
	EXPECT_EQ(Player::pointsForClearedLines(4), 800);
	EXPECT_EQ(Player::pointsForClearedLines(0), 0);
}

TEST(DropAndScoreTest, SoftDropMovesTwoRowsForZeroPointsHardDropAwardsTwenty) {
	PieceSequence seq(42);
	Player player(1, Point(1, 1), Point(24, 2), KeyBindings{ 'a', 'd', 'w', 'q', 's', 'x' });
	player.reset(seq);

	int startY = player.getBoard().getCurrentPiece().getPosition().getY();
	bool locked = false;
	player.applyAction(PlayerAction::SoftDrop, locked);
	EXPECT_FALSE(locked);
	EXPECT_EQ(player.getBoard().getCurrentPiece().getPosition().getY(), startY + 2);
	EXPECT_EQ(player.getScore(), 0);

	player.applyAction(PlayerAction::HardDrop, locked);
	EXPECT_TRUE(locked);
	EXPECT_EQ(player.getScore(), 20);
}

TEST(GarbageTest, AttackAmountsSharedGapsAndCurPieceCollisionLift) {
	EXPECT_EQ(Player::garbageForClearedLines(1), 0);
	EXPECT_EQ(Player::garbageForClearedLines(2), 1);
	EXPECT_EQ(Player::garbageForClearedLines(3), 2);
	EXPECT_EQ(Player::garbageForClearedLines(4), 4);

	Board board;
	// Place a locked block at row 19, col 5 and spawn a piece near row 17.
	board.setCell(19, 5, true, 9);
	ASSERT_TRUE(board.spawnPiece(PieceType::O));
	while (board.getCurrentPiece().getPosition().getY() < 16) {
		ASSERT_TRUE(board.moveDown());
	}
	int yBefore = board.getCurrentPiece().getPosition().getY();

	// Add 2 garbage lines with shared gaps at columns 2 and 7.
	ASSERT_TRUE(board.addGarbageLines(2, 2, 7));

	// Old locked block at row 19 should have moved up 2 rows to row 17.
	EXPECT_TRUE(board.getCell(17, 5).occupied);
	EXPECT_FALSE(board.getCell(17, 2).occupied);

	// Bottom 2 rows (18 and 19) must have 8 solid blocks and identical gaps at cols 2 and 7.
	for (int r = 18; r <= 19; ++r) {
		for (int c = 0; c < BOARD_WIDTH; ++c) {
			bool expectedOccupied = (c != 2 && c != 7);
			EXPECT_EQ(board.getCell(r, c).occupied, expectedOccupied);
		}
	}

	// Active O piece originally at rows 16..17 overlapped pushed row 17 -> lifted clear of row 17.
	EXPECT_LT(board.getCurrentPiece().getPosition().getY(), yBefore);
	EXPECT_TRUE(board.isValidPosition(board.getCurrentPiece()));
}

TEST(GarbageTest, TopOutWhenPushedAboveRowTwenty) {
	Board board;
	board.setCell(0, 4, true, 12);
	EXPECT_FALSE(board.addGarbageLines(1, 0, 9));
}

TEST(SequenceAndTieBreakTest, SevenBagSharedSequenceAndTieBreakRules) {
	PieceSequence seq(12345);
	std::set<PieceType> firstBag;
	for (size_t i = 0; i < 7; ++i) {
		firstBag.insert(seq.getPieceAt(i));
	}
	EXPECT_EQ(firstBag.size(), 7u);

	// Both players reading at independent indices see the exact same sequence.
	EXPECT_EQ(seq.getPieceAt(3), seq.getPieceAt(3));
	EXPECT_EQ(seq.getPieceAt(10), seq.getPieceAt(10));

	// Survival first; same-cycle tie-breaker uses higher score; equal score is TIE.
	EXPECT_EQ(Game::determineOutcome(true, 1000, false, 100), MatchOutcome::Player2Wins);
	EXPECT_EQ(Game::determineOutcome(false, 100, true, 1000), MatchOutcome::Player1Wins);
	EXPECT_EQ(Game::determineOutcome(true, 500, true, 300), MatchOutcome::Player1Wins);
	EXPECT_EQ(Game::determineOutcome(true, 300, true, 500), MatchOutcome::Player2Wins);
	EXPECT_EQ(Game::determineOutcome(true, 400, true, 400), MatchOutcome::Tie);
}
