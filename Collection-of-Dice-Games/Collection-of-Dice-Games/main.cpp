//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "ConsoleInput.h"
#include "Game.h"
#include "YachtDice.h"
#include "HighNumber.h"
#include "ShutTheBox.h"

#include <iostream>
#include <array>

int main() {
	std::array<Game*, 3> games = { new YachtDice(), new HighNumber(), new ShutTheBox()};

	std::cout << "=== Collection of Dice Games ===\n\n";
	std::cout << "게임을 선택하세요:\n";
	std::cout << "1. Yacht Dice\n";
	std::cout << "2. High Number\n";
	std::cout << "3. Shut the Box\n";

	int choice = 0;
	do {
		std::cout << "\n게임 번호: ";
		if (!ConsoleInput::ReadInteger(choice)) {
			for (Game* game : games)
				delete game;
			return 0;
		}
		if (choice < 1 || choice > 3) {
			std::cout << "잘못된 입력입니다. 번호를 다시 확인해주세요.\n";
		}
	} while (choice < 1 || choice > 3);
	games[choice - 1]->GameLoop();

	for (Game* game : games)
		delete game;
	return 0;
}
