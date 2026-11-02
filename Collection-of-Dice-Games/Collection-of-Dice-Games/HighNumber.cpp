//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "HighNumber.h"
#include "ConsoleInput.h"

#include <iostream>
#include <thread>
#include <chrono>


HighNumber::HighNumber() {
	dice = new Dice(100);
}

HighNumber::~HighNumber() {
	delete dice;
}

void HighNumber::GameLoop() {
	PrintGameRules();
	do {
		GameSet();
		if (!std::cin)
			break;
		GamePlay();
		if (!std::cin)
			break;
		GameEnd();
	} while (playAgain);
}

void HighNumber::PrintGameRules() {
	std::cout
		<< "=== High Number ===\n"
		<< "주사위를 굴려 나온 숫자가 높은 사람이 승리합니다.\n"
		<< "주사위는 1~100까지의 숫자가 나옵니다.\n";
}

void HighNumber::GameSet() {
	std::cout << "\n게임을 시작합니다.\n";
	playerValue = 0;
	comValue = 0;
}

void HighNumber::GamePlay() {
	std::cout << "\n플레이어의 턴입니다. /roll을 입력해 주사위를 굴려주세요.\n";
	if (!ConsoleInput::WaitForRoll()) {
		playAgain = false;
		return;
	}
	dice->Roll();
	playerValue = dice->GetValue();
	std::cout << "플레이어가 굴린 숫자: " << playerValue << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(1));

	std::cout << "\n컴퓨터의 턴입니다. 컴퓨터가 주사위를 굴리는 중입니다...\n";
	dice->Roll();
	comValue = dice->GetValue();
	std::this_thread::sleep_for(std::chrono::seconds(2));
	std::cout << "컴퓨터가 굴린 숫자: " << comValue << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(1));

	if (playerValue > comValue) std::cout << "플레이어 승리!\n";
	else if (playerValue < comValue) std::cout << "컴퓨터 승리!\n";
	else std::cout << "무승부!\n";
}

void HighNumber::GameEnd() {
	playAgain = false;
	if (!std::cin)
		return;

	std::cout << "\n게임이 종료되었습니다.\n";
	while (true) {
		std::cout << "다시 시작하시겠습니까? (1: 예, 0: 아니오): ";
		int input = 0;
		if (!ConsoleInput::ReadInteger(input))
			return;
		if (input == 0 || input == 1) {
			playAgain = (input == 1);
			return;
		}
		std::cout << "잘못된 입력입니다. 1 또는 0을 입력해주세요.\n";
	}
}