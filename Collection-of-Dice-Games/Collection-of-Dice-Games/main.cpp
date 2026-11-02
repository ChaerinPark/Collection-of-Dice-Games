//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "ConsoleInput.h"
#include "Game.h"
#include "YachtDice.h"
#include "HighNumber.h"

#include <iostream>
#include <array>

int main() {
	std::array<Game*, 2> games = { new YachtDice(), new HighNumber() };

	std::cout << "=== Collection of Dice Games ===\n\n";
	std::cout << "게임을 선택하세요:\n";
	std::cout << "1. Yacht Dice\n";
	std::cout << "2. High Number\n";

	int choice = 0;
	do {
		std::cout << "게임 번호: ";
		if (!ConsoleInput::ReadInteger(choice)) {
			for (Game* game : games)
				delete game;
			return 0;
		}
		if (choice < 1 || choice > 2) {
			std::cout << "잘못된 입력입니다. 번호를 다시 확인해주세요.\n";
		}
	} while (choice < 1 || choice > 2);
	games[choice - 1]->GameLoop();

	for (Game* game : games)
		delete game;
	return 0;
}
