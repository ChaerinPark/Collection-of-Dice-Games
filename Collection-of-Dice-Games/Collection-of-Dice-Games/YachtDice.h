//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include "Game.h"
#include "Dice.h"
#include <array>
#include <vector>

class YachtDice : public Game {
public:
    YachtDice();
    ~YachtDice();
    void GameLoop() override;
    void PrintGameRules() override;

private:
    void GameSet() override;
    void GamePlay() override;
    void GameEnd() override;

    void GameBoard();
    void DrawBoard();
    void DrawDices();
    void RollDices();

    int RollDicesForWhoGoesFirst();
    bool IsBoardFull() const;
    int AddRecordedScore(int total, int score);

    void ThinkingForComputer();

    std::vector<Dice*> dices;
    std::array<int, 12> playerBoard;
    std::array<int, 12> computerBoard;
    std::array<bool, 5> held{};
    std::array<int, 12> CalculateScores() const;

    int playerScore = 0;
    int computerScore = 0;

    bool playerTurn = true;
    bool playAgain = false;
    bool inputClosed = false;

    const std::array<const char*, 12> categoryNames = {
    "Ones", "Twos", "Threes", "Fours", "Fives", "Sixes",
    "Choice", "Four of a Kind", "Full House",
    "Small Straight", "Large Straight", "Yacht"
    };

    int SelectComputerCategory(const std::array<int, 12>& scores) const;

    bool RerollPlayerDice();
    bool RerollComputerDice();

    void DrawTurnScreen(int rollCount, int maxRolls);
};