//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include "Game.h"
#include "Dice.h"

#include <array>
#include <vector>

class Farkle : public Game {
public:
	Farkle();
	~Farkle();

	void GameLoop() override;
	void PrintGameRules() override;

private:
	void GameSet() override;
	void GamePlay() override;
	void GameEnd() override;

	void RollDiceForWhoGoesFirst();
	void PlayTurn();
	void RollUnheldDice();

	void DrawScoreBoard() const;
	void DrawDices(bool farkle) const;

	bool HasScoringDice() const;
	bool SelectPlayerDice();
	bool AskPlayerBank();
	bool ComputerWantsBank() const;
	bool CanBank() const;

	void SelectComputerDice();
	void CommitSelection(int mask);

	void AddTurnScoreToTotal();

	int UnheldMask() const;
	int RemainingCount() const;

	std::vector<int> ValuesOf(int mask) const;

	std::array<Dice*, 6> dices;
	std::array<bool, 6> held{};

	bool isAllFalse(const std::array<bool, 6>& arr);

	int playerTotal = 0;
	int computerTotal = 0;
	int turnScore = 0;

	bool isPlayerTurn = true;
	bool playerEntered = false;
	bool computerEntered = false;
	bool playAgain = false;
	bool inputClosed = false;
};
