//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include "Game.h"
#include "Dice.h"

class HighNumber : public Game {
public:
	HighNumber();
	~HighNumber();

	void GameLoop() override;
	void PrintGameRules() override;

private:
	void GameSet() override;
	void GamePlay() override;
	void GameEnd() override;

	Dice* dice;
	bool playAgain = false;

	int playerValue;
	int comValue;
};