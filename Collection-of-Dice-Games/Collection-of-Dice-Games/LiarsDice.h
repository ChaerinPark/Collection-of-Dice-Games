//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include "Game.h"
#include "Dice.h"

#include <array>

class LiarsDice : public Game {
public:
	LiarsDice();
	~LiarsDice();

	void GameLoop() override;
	void PrintGameRules() override;

private:
	void GameSet() override;
	void GamePlay() override;
	void GameEnd() override;

	void DecideFirstPlayer();
	void PlayRound();
	void StartRound();
	void RollAllDices();
	bool PlayerTurn();
	bool ComputerTurn();
	void InputPlayerBid();
	void SetBid(int quantity, int face, bool byPlayer);
	bool IsValidBid(int quantity, int face) const;
	void FindBestRaise(int& quantity, int& face, double& probability) const;
	void ChooseOpeningBid(int& quantity, int& face) const;
	void DrawTurnScreen();
	void ResolveChallenge();
	bool IsGameOver() const;
	int TotalDiceCount() const;

	std::array<Dice*, 5> playerDices{};
	std::array<Dice*, 5> computerDices{};
	int playerCount = 5;
	int computerCount = 5;

	int bidQuantity = 0;
	int bidFace = 0;
	bool hasBid = false;
	bool bidByPlayer = false;

	bool playerTurn = true;
	bool playAgain = false;
	bool inputClosed = false;
};
