#include "ConsoleInput.h"
//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "ShutTheBox.h"
#include "Color.h"

#include <iostream>
#include <chrono>
#include <thread>


ShutTheBox::ShutTheBox() : playerScore(0), comScore(0) {
	dices[0] = new Dice(6);
	dices[1] = new Dice(6);

	for (int i = 0; i < 9; ++i) {
		playerNumCards[i] = new card{ i + 1, false };
		comNumCards[i] = new card{ i + 1, false };
	}
}

ShutTheBox::~ShutTheBox() {
	for (int i = 0; i < 9; ++i) {
		delete playerNumCards[i];
		delete comNumCards[i];
	}
	for (int i = 0; i < 2; ++i) {
		delete dices[i];
	}
}

void ShutTheBox::GameLoop() {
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

void ShutTheBox::PrintGameRules() {
	std::cout
		<< "==================================\n\n"
		<< "=== Shut The Box ===\n"
		<< "두 개의 주사위를 굴려 나온 숫자의 합에 해당하는 카드 조합을 뒤집어야 합니다.\n"
		<< "예를 들어, 두 주사위 눈의 합이 7인 경우, 뒤집을 수 있는 카드의 조합은 다음과 같습니다:\n\n"
		<< "[ 7 ]\n[ 1 ] [ 6 ]\n[ 2 ] [ 5 ]\n[ 3 ] [ 4 ]\n[ 1 ] [ 2 ] [ 4 ]\n\n"
		<< "모든 카드를 뒤집으면 승리합니다.\n"
		<< "만약 두 플레이어 모두 모든 숫자 카드를 뒤집지 못한 경우, 뒤집히지 않은 카드의 합이 적은 사람이 승리합니다.\n\n"
		<< "==================================\n\n";
}

void ShutTheBox::GameSet() {
	std::cout << "\n게임을 시작합니다.\n";

	//카드 초기화
	for (card* c : playerNumCards)
		c->isFlipped = false;
	for (card* c : comNumCards)
		c->isFlipped = false;

	//점수 초기화
	playerScore = 0;
	comScore = 0;
}

void ShutTheBox::GamePlay() {
	RollDiceForWhoGoesFirst();

	for (int turn = 0; turn < 2; ++turn) {
		auto& cards = isPlayerTurn ? playerNumCards : comNumCards;
		int& score = isPlayerTurn ? playerScore : comScore;
		const char* name = isPlayerTurn ? "플레이어" : "컴퓨터";

		std::cout << '\n' << name << "의 턴입니다.\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));

		while (true) {
			if (isPlayerTurn) {
				std::cout << "/roll을 입력해 주사위를 굴려주세요: ";
				if (!ConsoleInput::WaitForRoll())
					return;
			}
			else {
				std::cout << std::flush;
				std::this_thread::sleep_for(std::chrono::seconds(2));
			}

			ClearConsole();
			DrawNumCards();

			int target = 0;
			for (Dice* dice : dices) {
				dice->Roll();
				dice->DrawDice();
				target += dice->GetValue();
			}
			std::cout << "주사위 합: " << target << '\n';

			// 비트 하나가 카드 한 장을 나타낸다.
			int available = 0;
			for (int i = 0; i < 9; ++i) {
				if (!cards[i]->isFlipped)
					available |= 1 << i;
			}

			std::vector<int> choices;
			for (int mask = 1; mask < (1 << 9); ++mask) {
				if ((mask & available) != mask)
					continue;

				int sum = 0;
				for (int i = 0; i < 9; ++i) {
					if (mask & (1 << i))
						sum += cards[i]->num;
				}
				if (sum == target)
					choices.push_back(mask);
			}

			if (choices.empty()) {
				std::this_thread::sleep_for(std::chrono::seconds(1));
				std::cout << "뒤집을 수 있는 카드 조합이 없으므로 턴을 종료합니다.\n";
				break;
			}

			int choice = 1;
			if (isPlayerTurn) {
				const int count = static_cast<int>(choices.size());

				for (int j = 0; j < count; ++j) {
					std::cout << j + 1 << ": ";
					for (int i = 0; i < 9; ++i) {
						if (choices[j] & (1 << i))
							std::cout << "[ " << cards[i]->num << " ] ";
					}
					std::cout << '\n';
				}

				do {
					std::cout << "조합 번호를 선택하세요 (1~" << count << "): ";
					if (!ConsoleInput::ReadInteger(choice))
						return;
				} while (choice < 1 || choice > count);
			}

			const int selected = choices[choice - 1];

			std::cout << (isPlayerTurn ? "플레이어가 고른 카드: " : "컴퓨터가 고른 카드: ");

			for (int i = 0; i < 9; ++i) {
				if (selected & (1 << i)) {
					cards[i]->isFlipped = true;
					std::cout << "[ " << cards[i]->num << " ] ";
				}
			}
			std::cout << '\n';

			if (!isPlayerTurn) {
				std::cout << std::flush;
				std::this_thread::sleep_for(std::chrono::seconds(2));
			}

			if (selected == available) {
				std::cout << name << " 승리! 모든 카드를 뒤집었습니다.\n";
				return;
			}
		}

		for (const card* c : cards) {
			if (!c->isFlipped)
				score += c->num;
		}
		isPlayerTurn = !isPlayerTurn;
	}

	std::cout << "\n남은 카드의 합 - 플레이어: " << playerScore
		<< ", 컴퓨터: " << comScore << '\n';

	if (playerScore == comScore)
		std::cout << "무승부입니다.\n";
	else
		std::cout << (playerScore < comScore ? "플레이어" : "컴퓨터")
		<< " 승리!\n";
}

void ShutTheBox::GameEnd() {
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

void ShutTheBox::RollDiceForWhoGoesFirst() {
	std::cout << "/roll을 입력해 주사위를 굴려 선공을 정해주세요.\n동점인 경우 플레이어가 선공입니다.\n";
	Dice dice(6);
	int playerRoll = 0;
	int comRoll = 0;

	if (!ConsoleInput::WaitForRoll()) {
		playAgain = false;
		return;
	}
	dice.Roll();
	dice.DrawDice();
	playerRoll = dice.GetValue();
	std::cout << "플레이어가 굴린 숫자: " << playerRoll << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(1));

	std::cout << "\n\r컴퓨터의 턴입니다. 컴퓨터가 주사위를 굴리는 중입니다...\n";
	dice.Roll();
	std::this_thread::sleep_for(std::chrono::seconds(2));
	dice.DrawDice();
	comRoll = dice.GetValue();
	std::cout << "\r\x1b[2k컴퓨터가 굴린 숫자: " << comRoll << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(1));

	if (playerRoll >= comRoll)
		std::cout << "플레이어 선공\n";
	else
		std::cout << "컴퓨터 선공\n";

	isPlayerTurn = playerRoll >= comRoll;
}

void ShutTheBox::DrawNumCards() {
	if (isPlayerTurn) {
		std::cout << "\n현재 플레이어의 숫자 카드:\n";
		for (int i = 0; i < 9; ++i) {
			if (!playerNumCards[i]->isFlipped) {
				std::cout << "[ " << playerNumCards[i]->num << " ] ";
			}
			else {
				std::cout << Color::Paint("[ - ] ", Color::Code::Gray);
			}
		}
	}
	else {
		std::cout << "\n\n현재 컴퓨터의 숫자 카드:\n";
		for (int i = 0; i < 9; ++i) {
			if (!comNumCards[i]->isFlipped) {
				std::cout << "[ " << comNumCards[i]->num << " ] ";
			}
			else {
				std::cout << Color::Paint("[ - ] ", Color::Code::Gray);
			}
		}
	}
	std::cout << "\n";
}