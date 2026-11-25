#pragma once
#include "Player.h"
#include "Piece.h"
#include <vector>
#define PLAYER_COUNT 2
class Game 
{
	Player players[PLAYER_COUNT];
	std::vector<pieceType> nextPieces;

public:
	Game();
	void StartGame();
	void MainGameLoop();
	bool PlayerHasLost(int playerID);
	void GameOver(int lostPlayerID);

};