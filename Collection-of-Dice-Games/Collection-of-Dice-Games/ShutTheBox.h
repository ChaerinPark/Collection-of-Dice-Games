//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include "Game.h"
#include "Dice.h"

#include <array>

struct card {
	int num;
	bool isFlipped;
};

class ShutTheBox : public Game {
public:
	ShutTheBox();
	~ShutTheBox();
	void GameLoop() override;
	void PrintGameRules() override;

private:
	void GameSet() override;
	void GamePlay() override;
	void GameEnd() override;

	void RollDiceForWhoGoesFirst();
	void DrawNumCards();

	std::array<Dice*, 2> dices;
	std::array<card*, 9> playerNumCards;
	std::array<card*, 9> comNumCards;

	int playerScore;
	int comScore;

	bool playAgain = false;
	bool isPlayerTurn = true;
};