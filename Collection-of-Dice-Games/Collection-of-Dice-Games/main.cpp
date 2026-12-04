//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "ConsoleInput.h"
#include "Game.h"
#include "YachtDice.h"
#include "HighNumber.h"
#include "ShutTheBox.h"
#include "Farkle.h"
#include "LiarsDice.h"

#include <iostream>
#include <array>

int main() {
	std::array<Game*, 5> games
		= { new HighNumber(), new YachtDice(), new ShutTheBox(), new Farkle(), new LiarsDice() };

	std::cout << "=== Collection of Dice Games ===\n\n";
	std::cout << "게임을 선택하세요:\n";
	std::cout << "1. High Number\n";
	std::cout << "2. Yacht Dice\n";
	std::cout << "3. Shut the Box\n";
	std::cout << "4. Farkle\n";
	std::cout << "5. Liars Dice\n";

	int choice = 0;
	do {
		std::cout << "\n게임 번호: ";
		if (!ConsoleInput::ReadInteger(choice)) {
			for (Game* game : games)
				delete game;
			return 0;
		}
		if (choice < 1 || choice > 6) {
			std::cout << "잘못된 입력입니다. 번호를 다시 확인해주세요.\n";
		}
	} while (choice < 1 || choice > 6);
	games[choice - 1]->GameLoop();

	for (Game* game : games)
		delete game;
	return 0;
}
