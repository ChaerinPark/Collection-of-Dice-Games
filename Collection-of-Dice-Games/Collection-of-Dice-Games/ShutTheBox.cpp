#include "ConsoleInput.h"
//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "ShutTheBox.h"

#include <iostream>
#include <chrono>
#include <thread>


ShutTheBox::ShutTheBox() {
	dices[0] = new Dice(6);
	dices[1] = new Dice(6);

	for (int i = 0; i < 9; ++i) {
		playerNumCards[i] = new card{i + 1, false};
		comNumCards[i] = new card{i + 1, false};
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
		<< "=== Shut The Box ===\n"
		<< "두 개의 주사위를 굴려 나온 숫자의 합에 해당하는 카드 조합을 뒤집어야 합니다.\n"
		<< "예를 들어, 두 주사위 눈의 합이 7인 경우, 뒤집을 수 있는 카드의 조합은 다음과 같습니다:\n\n"
		<< "[ 7 ]\n[ 1 ] [ 6 ]\n[ 2 ] [ 5 ]\n[ 3 ] [ 4 ]\n\n"
		<< "모든 카드를 뒤집으면 승리합니다.\n"
		<< "만약 두 플레이어 모두 모든 숫자 카드를 뒤집지 못한 경우, 뒤집히지 않은 카드의 합이 적은 사람이 승리합니다.\n\n";
}

void ShutTheBox::GameSet() {
	std::cout << "\n게임을 시작합니다.\n";
	RollDiceForWhoGoesFirst();
}

void ShutTheBox::GamePlay() {
	// 게임 플레이 로직 구현
	DrawNumCards();

	//해당 게임은 각각 한 번씩의 턴만 주어짐
	//차례인 사람이 주사위 2개를 굴림 -> 주사위 그림
	//나온 주사위 눈의 합을 계산
	//차례인 사람이 뒤집을 수 있는 카드 조합을 띄워줌
	//선택한 카드 조합이 유효한지 확인
	//유효하면 선택한 카드 조합을 뒤집음
	//차례인 사람이 모든 카드를 뒤집었는지 확인
	//뒤집지 않은 카드가 있으면 다시 주사위를 굴림
	//차례인 사람이 모든 카드를 뒤집었으면 게임 종료 -> 승리
	//차례인 사람이 모든 카드를 뒤집지 못하고 주사위를 굴릴 수 없으면 상대에게 턴이 넘어감
	//상대도 같은 과정을 반복하고, 모든 카드를 뒤집었거나 더 이상 뒤집을 수 있는 카드가 없으면 게임 종료
	//게임 종료 시, 뒤집히지 않은 카드의 합을 계산하여 승자를 결정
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
	playerRoll = dice.GetValue();
	std::cout << "플레이어가 굴린 숫자: " << playerRoll << '\n';

	std::this_thread::sleep_for(std::chrono::seconds(1));

	std::cout << "\n컴퓨터의 턴입니다. 컴퓨터가 주사위를 굴리는 중입니다...\n";
	dice.Roll();
	comRoll = dice.GetValue();
	std::this_thread::sleep_for(std::chrono::seconds(2));
	std::cout << "컴퓨터가 굴린 숫자: " << comRoll << '\n';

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
				std::cout << "[ - ] ";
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
				std::cout << "[ - ] ";
			}
		}
	}
	std::cout << "\n";
}