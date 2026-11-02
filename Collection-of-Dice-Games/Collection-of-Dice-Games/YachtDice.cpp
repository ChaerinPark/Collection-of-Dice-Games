//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "YachtDice.h"
#include "ConsoleInput.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <string>
#include <thread>
#include <chrono>


// ------ Public -------


YachtDice::YachtDice() {
	for (int i = 0; i < 5; ++i) {
		dices.push_back(new Dice(6));
	}
}

YachtDice::~YachtDice() {
	for (auto dice : dices) {
		delete dice;
	}
}

void YachtDice::GameLoop() {
	PrintGameRules();
	do {
		GameSet();
		if (inputClosed)
			break;
		GamePlay();
		if (inputClosed)
			break;
		GameEnd();
	} while (playAgain);
}

void YachtDice::PrintGameRules() {
	std::cout
		<< "=== Yacht Dice ===\n"
		<< "주사위 5개를 굴려 각 항목에 점수를 기록합니다. 총점이 높은 사람이 승리합니다.\n"
		<< "각 턴에는 5개를 한 번 굴리고, 빈 점수표에 채워넣을 수 있습니다.\n"
		<< "플레이어가 모두 점수판을 채우면 게임이 종료되며, 조건 미충족 항목에는 0점을 기록합니다.\n\n"
		<< "Ones ~ Sixes   : 해당 눈이 나온 주사위의 합 (예: Twos는 2의 합).\n"
		<< "Choice         : 모든 주사위의 합. 최대 30점.\n"
		<< "Four of a Kind : 같은 눈 4개 이상이면 해당 눈 4개의 합, 최대 24점.\n"
		<< "Full House     : 중복되는 눈이 각각 3개, 2개면 25점. (예: 1이 3개, 5가 2개)\n"
		<< "Small Straight : 연속되는 숫자가 4개 있으면 30점.\n"
		<< "Large Straight : 연속되는 숫자가 5개 있으면 30점.\n"
		<< "Yacht          : 다섯 개의 눈이 모두 같으면 50점.\n\n"
		<< "선공은 주사위 5개의 합이 큰 쪽이며, 동점이면 다시 굴립니다.\n";
}


// ------ Private -------


void YachtDice::GameSet() {
	playerScore = 0;
	computerScore = 0;

	playerBoard.fill(-1);
	computerBoard.fill(-1);

	playAgain = false;
	inputClosed = false;

	int playerSum;
	int computerSum;

	std::cout << "\n=== 선공 결정 ===\n";
	std::cout << "/roll을 입력해 주사위를 굴려주세요.\n";
	do {
		if (!ConsoleInput::WaitForRoll()) {
			inputClosed = true;
			return;
		}
		playerSum = RollDicesForWhoGoesFirst();
		std::cout << "\n플레이어: " << playerSum << '\n';
		DrawDices();

		std::cout << "\n컴퓨터가 주사위를 굴리는 중입니다...\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));

		computerSum = RollDicesForWhoGoesFirst();
		std::cout << "\n컴퓨터: " << computerSum << '\n';
		DrawDices();
		if (playerSum == computerSum) {
			std::this_thread::sleep_for(std::chrono::seconds(1));
			std::cout << "\n동점이므로 다시 굴립니다.\n";
		}
	} while (playerSum == computerSum);
	playerTurn = playerSum > computerSum;
	std::cout << (playerTurn ? "\n플레이어 선공\n" : "\n컴퓨터 선공\n");
	std::this_thread::sleep_for(std::chrono::seconds(1));
}

void  YachtDice::GamePlay() {
	while (!IsBoardFull()) {
		DrawBoard();
		if (playerTurn) {
			std::cout << "\n[플레이어의 턴]\n/roll을 입력해 주사위를 굴려주세요.\n";
			if (!ConsoleInput::WaitForRoll()) {
				inputClosed = true;
				return;
			}
			RollDices();
			DrawDices();
			GameBoard();
		}
		else {
			std::cout << "\n[컴퓨터의 턴]\n컴퓨터가 주사위를 굴리는 중입니다...\n";
			std::this_thread::sleep_for(std::chrono::seconds(2));
			RollDices();
			DrawDices();
			ThinkingForComputer();
			GameBoard();
		}
		if (inputClosed) {
			return;
		}
		playerTurn = !playerTurn;
	}
}

void YachtDice::GameEnd() {
	playAgain = false;
	if (inputClosed)
		return;

	DrawBoard();
	std::cout << "\n최종 점수 - 플레이어: " << playerScore
		<< ", 컴퓨터: " << computerScore << '\n';
	if (playerScore > computerScore) std::cout << "플레이어 승리!\n";
	else if (playerScore < computerScore) std::cout << "컴퓨터 승리!\n";
	else std::cout << "무승부!\n";
	while (true) {
		std::cout << "다시 시작하시겠습니까? (1: 예, 0: 아니오): ";
		int answer = 0;
		if (!ConsoleInput::ReadInteger(answer)) {
			inputClosed = true;
			return;
		}
		if (answer == 0 || answer == 1) {
			playAgain = answer == 1;
			return;
		}
		std::cout << "0 또는 1을 입력하세요.\n";
	}
}

void YachtDice::GameBoard() {
	const auto scores = CalculateScores();
	auto& board = playerTurn ? playerBoard : computerBoard;
	int selected = -1;
	if (playerTurn) {
		std::cout << "\n기록 가능한 항목 (조건 미충족 시 0점):\n";
		for (int i = 0; i < 12; ++i) {
			if (board[i] < 0) {
				std::cout << i + 1 << ". " << categoryNames[i]
					<< ": " << scores[i] << "점\n";
			}
		}
		bool finished = false;
		while (finished == false) {
			std::cout << "기록할 항목 번호: ";
			int number = 0;
			if (!ConsoleInput::ReadInteger(number)) {
				inputClosed = true;
				return;
			}
			if (number >= 1 && number <= 12 && board[number - 1] < 0) {
				selected = number - 1;
				playerScore = AddRecordedScore(playerScore, scores[selected]);
				finished = true;
			}
			else if (number < 1 || number > 12)
				std::cout << "잘못된 번호입니다. 1~12 중 하나를 선택하세요.\n";
			else
				std::cout << "이미 기록한 항목은 선택할 수 없습니다.\n아직 기록하지 않은 1~12번 항목 중 하나를 선택하세요.\n";
		}
	}
	else {
		for (int i = 0; i < 12; ++i) {
			if (board[i] < 0 && (selected < 0 || scores[i] > scores[selected])) {
				selected = i;
			}
		}
		computerScore = AddRecordedScore(computerScore, scores[selected]);
	}

	board[selected] = scores[selected];

	std::cout << categoryNames[selected] << "에 " << scores[selected] << "점 기록\n";
}

void YachtDice::DrawBoard() {
	const std::string line = "+-------------------+-------+-------+";
	std::cout << '\n' << line << "\n|    Score Board    |  Me   |  Com  |\n" << line << '\n';
	for (int i = 0; i < 12; ++i) {
		std::cout << "| " << std::left << std::setw(17) << categoryNames[i]
			<< " | " << std::right << std::setw(5)
			<< (playerBoard[i] < 0 ? "-" : std::to_string(playerBoard[i]))
			<< " | " << std::setw(5)
			<< (computerBoard[i] < 0 ? "-" : std::to_string(computerBoard[i])) << " |\n";
		if (i == 5 || i == 6) std::cout << line << '\n';
	}
	std::cout << line << "\n| Total             | " << std::setw(5) << playerScore
		<< " | " << std::setw(5) << computerScore << " |\n" << line << '\n';
}

void YachtDice::DrawDices() {
	for (int row = 0; row < 5; ++row) {
		for (std::size_t i = 0; i < dices.size(); ++i) {
			std::cout << dices[i]->GetDrawingLine(row) << "  ";
		}
		std::cout << '\n';
	}
}

void YachtDice::RollDices() {
	for (auto& dice : dices) {
		dice->Roll();
	}
}


int YachtDice::RollDicesForWhoGoesFirst() {
	int sum = 0;
	for (const auto& dice : dices) {
		dice->Roll();
		sum += dice->GetValue();
	}
	return sum;
}

bool YachtDice::IsBoardFull() const {
	for (int i = 0; i < 12; ++i) {
		if (playerBoard[i] < 0 || computerBoard[i] < 0) {
			return false;
		}
	}
	return true;
}

int YachtDice::AddRecordedScore(int total, int score) {
	return total + std::max(score, 0);
}


void YachtDice::ThinkingForComputer() {
	std::cout << "Thinking";
	for (int i = 0; i < 6; ++i) {
		std::this_thread::sleep_for(std::chrono::seconds(1));
		std::cout << ". " << std::flush;
	}

	std::cout << '\n';
}

std::array<int, 12> YachtDice::CalculateScores() const {
	std::array<int, 7> counts{};
	std::array<int, 12> scores{};
	int sum = 0;
	for (const Dice* dice : dices) {
		++counts[dice->GetValue()];
		sum += dice->GetValue();
	}
	bool hasPair = false;
	bool hasTriple = false;
	for (int face = 1; face <= 6; ++face) {
		scores[face - 1] = counts[face] * face;
		if (counts[face] >= 4) {
			scores[7] = face * 4;
		}
		if (counts[face] == 2) hasPair = true;
		if (counts[face] == 3) hasTriple = true;
		if (counts[face] == 5) scores[11] = 50;
	}
	scores[6] = sum;
	scores[8] = hasPair && hasTriple ? 25 : 0;
	for (int start = 1; start <= 3; ++start) {
		if (counts[start] && counts[start + 1] &&
			counts[start + 2] && counts[start + 3]) {
			scores[9] = 30;
		}
	}
	if ((counts[1] && counts[2] && counts[3] && counts[4] && counts[5]) ||
		(counts[2] && counts[3] && counts[4] && counts[5] && counts[6])) {
		scores[10] = 30;
	}
	return scores;
}
