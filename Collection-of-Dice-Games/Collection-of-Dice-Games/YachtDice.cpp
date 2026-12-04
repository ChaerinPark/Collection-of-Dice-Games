//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "YachtDice.h"
#include "ConsoleInput.h"
#include "Color.h"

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
		<< "==================================\n\n"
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
		<< "선공은 주사위 5개의 합이 큰 쪽이며, 동점이면 다시 굴립니다.\n\n"
		<< "==================================\n\n";
}


// ------ Private -------


void YachtDice::GameSet() {
	playerScore = 0;
	computerScore = 0;

	playerBoard.fill(-1);
	computerBoard.fill(-1);

	playAgain = false;
	inputClosed = false;
	held.fill(false);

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

void YachtDice::GamePlay() {
	constexpr int maxRolls = 3;

	// 선공 결정 화면에서 게임 화면으로 넘어갈 때 한 번만 지운다.
	std::cout << "\x1b[2J\x1b[H";

	while (!IsBoardFull()) {
		DrawTurnScreen(0, maxRolls);

		if (playerTurn) {
			std::cout << "/roll을 입력해 주사위를 굴려주세요.\n";
			if (!ConsoleInput::WaitForRoll()) {
				inputClosed = true;
				return;
			}
		}
		else {
			std::cout << "컴퓨터가 주사위를 굴리는 중입니다...\n" << std::flush;
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}

		RollDices();
		DrawTurnScreen(1, maxRolls);

		for (int roll = 2; roll <= maxRolls; ++roll) {
			const bool rerolled = playerTurn ? RerollPlayerDice() : RerollComputerDice();

			if (inputClosed)
				return;
			if (!rerolled)
				break;

			DrawTurnScreen(roll, maxRolls);
		}

		GameBoard();
		if (inputClosed)
			return;

		// 다음 화면이 기록 결과를 지우기 전에 읽을 시간을 준다.
		std::cout << std::flush;
		std::this_thread::sleep_for(std::chrono::seconds(2));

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
		selected = SelectComputerCategory(scores);
		if (selected < 0)
			return;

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
			std::cout << Color::Paint(dices[i]->GetDrawingLine(row),
				held[i] ? Color::Code::Green : Color::Code::None) << "  ";
		}
		std::cout << '\n';
	}
}

void YachtDice::RollDices() {
	held.fill(false);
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

int YachtDice::SelectComputerCategory(
	const std::array<int, 12>& scores) const {
	constexpr int choiceIndex = 6;
	constexpr int specialPriority[] = { 11, 10, 9, 8, 7 };

	for (int index : specialPriority) {
		if (computerBoard[index] < 0 && scores[index] > 0)
			return index;
	}

	//숫자 항목
	for (int index = 5; index >= 0; --index) {
		const int face = index + 1;
		if (computerBoard[index] < 0 && scores[index] >= face * 3)
			return index;
	}

	const int filledCount = 12 - static_cast<int>(
		std::count(computerBoard.begin(), computerBoard.end(), -1));

	//choice
	int choiceMinimum = 23;
	if (filledCount >= 8)
		choiceMinimum = 17;
	else if (filledCount >= 4)
		choiceMinimum = 20;

	const bool choiceOpen = computerBoard[choiceIndex] < 0;
	if (choiceOpen && scores[choiceIndex] >= choiceMinimum)
		return choiceIndex;

	int best = -1;
	for (int index = 0; index < 12; ++index) {
		if (index == choiceIndex || computerBoard[index] >= 0)
			continue;

		if (best < 0 || scores[index] > scores[best])
			best = index;
	}

	if (best >= 0 && scores[best] > 0)
		return best;

	if (choiceOpen)
		return choiceIndex;

	return best;
}

bool YachtDice::RerollPlayerDice() {
	while (true) {
		std::cout << "다시 굴릴 위치를 입력하세요 "
			<< "(예: 135, 0: 점수 기록): ";

		int positions = 0;
		if (!ConsoleInput::ReadInteger(positions)) {
			inputClosed = true;
			return false;
		}

		if (positions == 0)
			return false;

		std::array<bool, 5> reroll{};
		bool valid = positions > 0;

		for (int number = positions; valid && number > 0; number /= 10) {
			const int position = number % 10;
			if (position < 1 || position > 5 || reroll[position - 1])
				valid = false;
			else
				reroll[position - 1] = true;
		}

		if (!valid) {
			std::cout << "1~5 사이의 위치를 중복 없이 입력해주세요.\n";
			continue;
		}

		for (std::size_t i = 0; i < dices.size(); ++i) {
			held[i] = !reroll[i];
			if (reroll[i])
				dices[i]->Roll();
		}
		return true;
	}
}

bool YachtDice::RerollComputerDice() {
	constexpr int choiceIndex = 6;
	constexpr int fourOfAKindIndex = 7;
	constexpr int yachtIndex = 11;

	const auto scores = CalculateScores();
	const int selected = SelectComputerCategory(scores);
	if (selected < 0)
		return false;

	const int filledCount = 12 - static_cast<int>(
		std::count(computerBoard.begin(), computerBoard.end(), -1));

	int choiceMinimum = 23;
	if (filledCount >= 8)
		choiceMinimum = 17;
	else if (filledCount >= 4)
		choiceMinimum = 20;

	if (selected > choiceIndex && scores[selected] > 0)
		return false;
	if (selected < choiceIndex && scores[selected] >= (selected + 1) * 3)
		return false;
	if (selected == choiceIndex && scores[selected] >= choiceMinimum)
		return false;

	const bool choiceOpen = computerBoard[choiceIndex] < 0;
	const bool matchingCategoryOpen =
		computerBoard[fourOfAKindIndex] < 0 ||
		computerBoard[yachtIndex] < 0;

	int keepFace = 0;
	int mostMatches = 1;

	for (int face = 6; face >= 1; --face) {
		const int matches = scores[face - 1] / face;
		const bool upperOpen = computerBoard[face - 1] < 0;

		if ((upperOpen || matchingCategoryOpen) && matches > mostMatches) {
			keepFace = face;
			mostMatches = matches;
		}
	}

	std::array<bool, 5> reroll{};
	bool hasReroll = false;

	for (std::size_t i = 0; i < dices.size(); ++i) {
		const int face = dices[i]->GetValue();
		const bool keep = keepFace != 0 ? face == keepFace
			: choiceOpen && face >= 5;
		reroll[i] = !keep;
		if (reroll[i])
			hasReroll = true;
	}

	if (!hasReroll)
		return false;

	std::cout << "컴퓨터가 다시 굴릴 주사위:";
	for (std::size_t i = 0; i < dices.size(); ++i) {
		if (reroll[i])
			std::cout << ' ' << i + 1 << "번";
	}
	std::cout << '\n' << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(2));

	for (std::size_t i = 0; i < dices.size(); ++i) {
		held[i] = !reroll[i];
		if (reroll[i])
			dices[i]->Roll();
	}
	return true;
}

void YachtDice::DrawTurnScreen(int rollCount, int maxRolls) {
	std::cout << "\x1b[2J\x1b[H";  // 화면을 지우고 커서를 맨 위로 이동
	DrawBoard();

	std::cout << "[주사위 굴림: " << rollCount << " / " << maxRolls << "]\n";

	if (rollCount > 0)
		DrawDices();
	else
		std::cout << "\n\n\n\n\n";	// 주사위 그려질 자리 확보

	std::cout << (playerTurn ? "\n[플레이어의 턴]\n" : "\n[컴퓨터의 턴]\n") << std::flush;
}
