//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "Game.h"
#include "ConsoleInput.h"
#include "Dice.h"

#include <chrono>
#include <thread>

bool Game::RollDiceForWhoGoesFirst() {
    std::cout << "/roll을 입력해 주사위를 굴려 선공을 정해주세요.\n"
        << "동점인 경우 플레이어가 선공입니다.\n";

    Dice dice(6);
    if (!ConsoleInput::WaitForRoll())
        return false;

    dice.Roll();
    dice.DrawDice();
    const int playerRoll = dice.GetValue();
    std::cout << "플레이어가 굴린 숫자: " << playerRoll << '\n';

    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "\n\r컴퓨터의 턴입니다. 컴퓨터가 주사위를 굴리는 중입니다...\n";
    dice.Roll();
    std::this_thread::sleep_for(std::chrono::seconds(2));
    dice.DrawDice();
    const int computerRoll = dice.GetValue();
    std::cout << "\r\x1b[2k컴퓨터가 굴린 숫자: " << computerRoll << '\n';
    std::this_thread::sleep_for(std::chrono::seconds(1));

    isPlayerTurn = playerRoll >= computerRoll;
    std::cout << (isPlayerTurn ? "플레이어 선공\n" : "컴퓨터 선공\n");
    return true;
}

bool Game::DecideFirstPlayer() {
    return RollDiceForWhoGoesFirst();
}

void Game::PrintGameStart() const {
    std::cout << "\n게임을 시작합니다.\n";
}

bool Game::AskPlayAgain() {
    while (true) {
        std::cout << "다시 시작하시겠습니까? (1: 예, 0: 아니오): ";
        int answer = 0;
        if (!ConsoleInput::ReadInteger(answer))
            return false;
        if (answer == 0 || answer == 1)
            return answer == 1;
        std::cout << "0 또는 1을 입력하세요.\n";
    }
}
