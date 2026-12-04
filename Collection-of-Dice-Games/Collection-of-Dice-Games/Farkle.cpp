//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "Farkle.h"
#include "ConsoleInput.h"
#include "Color.h"

#include <chrono>
#include <cstddef>
#include <iostream>
#include <thread>
#include <vector>

namespace {
	constexpr int kTargetScore = 10000;
	constexpr int kEntryScore = 500;

	int TripleScore(int face) {
		return face == 1 ? 1000 : face * 100;
	}

	// 선택한 주사위 눈들의 점수를 계산한다.
	int ScoreValues(const std::vector<int>& values) {
		std::array<int, 7> counts{};
		for (int value : values)
			++counts[value];

		if (values.size() == 6) {
			int pairs = 0;
			bool straight = true;
			for (int face = 1; face <= 6; ++face) {
				if (counts[face] == 2) ++pairs;
				if (counts[face] != 1) straight = false;
			}
			if (straight || pairs == 3)
				return 1500;
		}

		int score = 0;
		for (int face = 1; face <= 6; ++face) {
			const int count = counts[face];
			if (count >= 3)
				score += TripleScore(face) << (count - 3);
			else if (face == 1)
				score += count * 100;
			else if (face == 5)
				score += count * 50;
		}
		return score;
	}

	// 점수에 기여하지 않는 주사위가 섞이지 않은 선택만 유효하다.
	bool IsValidSelection(const std::vector<int>& values) {
		const int total = ScoreValues(values);
		if (total <= 0)
			return false;

		for (std::size_t skip = 0; skip < values.size(); ++skip) {
			std::vector<int> rest;
			for (std::size_t i = 0; i < values.size(); ++i) {
				if (i != skip)
					rest.push_back(values[i]);
			}
			if (ScoreValues(rest) == total)
				return false;
		}
		return true;
	}
}


Farkle::Farkle() {
	for (Dice*& dice : dices)
		dice = new Dice(6);
}

Farkle::~Farkle() {
	for (Dice* dice : dices)
		delete dice;
}

void Farkle::GameLoop() {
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

void Farkle::PrintGameRules() {
	ClearConsole();

	std::cout
		<< "==================================\n\n"
		<< "=== Farkle ===\n"
		<< "주사위 6개를 굴려 점수 조합을 보관하고, 턴 점수를 쌓는 게임입니다.\n"
		<< "먼저 " << kTargetScore << "점 이상이 되면 상대에게 마지막 턴이 주어지며, 최종 총점이 높은 사람이 승리합니다.\n\n"
		<< "[점수 조합]\n"
		<< "1: 100점, 5: 50점\n"
		<< "같은 눈 3개: 1은 1000점, 나머지는 눈 x 100점 (예: 2가 3개면 200점)\n"
		<< "같은 눈 4개 이상: 3개 점수에서 한 개 늘 때마다 2배 (4개 2배, 5개 4배, 6개 8배)\n"
		<< "1~6 스트레이트 (6개 주사위가 모두 다른 눈): 1500점\n"
		<< "눈 쌍 3개 (예: 2, 2 / 3, 3 / 4, 4): 1500점\n\n"
		<< "[진행 방법]\n"
		<< "1. 주사위를 굴린 뒤 점수가 나는 주사위의 위치를 입력해 보관합니다. 점수에 기여하지 않는 주사위는 보관할 수 없습니다.\n"
		<< "2. 보관 후 남은 주사위로 계속 굴리거나, 이번 턴 점수를 확정할 수 있습니다.\n"
		<< "3. 주사위 6개를 모두 보관하면 핫 다이스! 6개를 다시 굴릴 수 있습니다.\n"
		<< "4. 굴렸을 때 점수가 나는 주사위가 하나도 없으면 Farkle! 이번 턴 점수를 모두 잃습니다.\n"
		<< "5. 처음 점수를 확정하려면 이번 턴 점수가 " << kEntryScore << "점 이상이어야 합니다.\n\n"
		<< "==================================\n\n";
}

void Farkle::GameSet() {
	std::cout << "\n게임을 시작합니다.\n";

	playerTotal = 0;
	computerTotal = 0;
	playerEntered = false;
	computerEntered = false;
	playAgain = false;
	inputClosed = false;

	RollDiceForWhoGoesFirst();
}

void Farkle::GamePlay() {
	bool finalRound = false;
	while (true) {
		PlayTurn();
		if (inputClosed || finalRound)
			return;

		if (playerTotal >= kTargetScore || computerTotal >= kTargetScore) {
			finalRound = true;
			std::cout << "\n" << kTargetScore << "점 이상 달성! 상대에게 마지막 턴이 주어집니다.\n";
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}
		isPlayerTurn = !isPlayerTurn;
	}
}

void Farkle::GameEnd() {
	playAgain = false;
	if (inputClosed)
		return;

	std::cout << "\n최종 점수 - 플레이어: " << playerTotal
		<< ", 컴퓨터: " << computerTotal << '\n';
	if (playerTotal > computerTotal)
		std::cout << "플레이어 승리!\n";
	else if (playerTotal < computerTotal)
		std::cout << "컴퓨터 승리!\n";
	else
		std::cout << "무승부!\n";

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

void Farkle::RollDiceForWhoGoesFirst() {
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

//held의 모든 값이 false인지 확인하는 함수
bool Farkle::isAllFalse(const std::array<bool, 6>& arr) {
	for (bool value : arr) {
		if (value) {
			return false;
		}
	}
	return true;
}

void Farkle::PlayTurn() {
	turnScore = 0;
	held.fill(false);
	bool firstRoll = true;

	while (true) {
		ClearConsole();
		DrawScoreBoard();

		if (isPlayerTurn) {
			// 턴의 첫 굴림만 /roll로 시작하고, 보관 후의 재굴림은 자동으로 진행한다.
			if (firstRoll) {
				std::cout << "/roll을 입력해 주사위를 굴려주세요.\n";
				if (!ConsoleInput::WaitForRoll()) {
					inputClosed = true;
					return;
				}
			}
		}
		else {
			std::cout << "컴퓨터가 주사위를 굴리는 중입니다...\n" << std::flush;
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}
		firstRoll = false;

		RollUnheldDice();
		const bool farkle = !HasScoringDice();
		DrawDices(farkle);

		if (farkle) {
			std::cout << "\nFarkle! 점수가 나는 주사위가 없어 이번 턴 점수 "
				<< turnScore << "점을 잃었습니다.\n";
			turnScore = 0;
			std::this_thread::sleep_for(std::chrono::seconds(2));
			return;
		}

		if (isPlayerTurn) {
			if (!SelectPlayerDice()) {
				inputClosed = true;
				return;
			}
		}
		else {
			SelectComputerDice();
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}

		if (RemainingCount() == 0) {
			held.fill(false);
			std::cout << "핫 다이스! 주사위 6개를 모두 다시 굴릴 수 있습니다.\n";
		}

		const bool bank = isPlayerTurn ? AskPlayerBank() : ComputerWantsBank();
		if (inputClosed)
			return;

		if (!isPlayerTurn) {
			std::cout << (bank ? "컴퓨터가 점수를 확정합니다.\n" : "컴퓨터가 계속 굴립니다.\n");
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}

		if (bank) {
			AddTurnScoreToTotal();
			return;
		}
	}
}

void Farkle::RollUnheldDice() {
	for (std::size_t i = 0; i < dices.size(); ++i) {
		if (!held[i])
			dices[i]->Roll();
	}
}

void Farkle::DrawScoreBoard() const {
	std::cout << "=== Farkle (목표: " << kTargetScore << "점) ===\n"
		<< "플레이어: " << playerTotal << "점   컴퓨터: " << computerTotal << "점\n"
		<< "이번 턴 점수: " << turnScore << "점\n"
		<< (isPlayerTurn ? "[플레이어의 턴]\n" : "[컴퓨터의 턴]\n");
}

void Farkle::DrawDices(bool farkle) const {
	for (int row = 0; row < 5; ++row) {
		for (std::size_t i = 0; i < dices.size(); ++i) {
			Color::Code color = Color::Code::None;
			if (farkle)
				color = Color::Code::Red;
			else if (held[i])
				color = Color::Code::Green;
			std::cout << Color::Paint(dices[i]->GetDrawingLine(row), color) << "  ";
		}
		std::cout << '\n';
	}

	for (std::size_t i = 0; i < dices.size(); ++i) {
		std::cout << "    " << (held[i] ? '-' : static_cast<char>('1' + i)) << "      ";
	}
	std::cout << '\n';
}

bool Farkle::HasScoringDice() const {
	const int unheld = UnheldMask();
	for (int mask = unheld; mask > 0; mask = (mask - 1) & unheld) {
		if (IsValidSelection(ValuesOf(mask)))
			return true;
	}
	return false;
}

bool Farkle::SelectPlayerDice() {
	const int unheld = UnheldMask();
	while (true) {
		std::cout << "보관할 주사위 위치를 입력하세요 (예: 135, '-'는 이미 보관된 주사위): ";
		int positions = 0;
		if (!ConsoleInput::ReadInteger(positions))
			return false;

		int mask = 0;
		bool valid = positions > 0;
		for (int number = positions; valid && number > 0; number /= 10) {
			const int position = number % 10;
			if (position < 1 || position > 6) {
				valid = false;
				continue;
			}
			const int bit = 1 << (position - 1);
			if ((mask & bit) || !(unheld & bit))
				valid = false;
			else
				mask |= bit;
		}

		if (!valid) {
			std::cout << "보관할 수 없는 위치입니다. 보관되지 않은 1~6 위치를 중복 없이 입력하세요.\n";
			continue;
		}
		if (!IsValidSelection(ValuesOf(mask))) {
			std::cout << "점수가 나는 주사위만 보관할 수 있습니다. 점수에 기여하지 않는 주사위가 섞였습니다.\n";
			continue;
		}

		CommitSelection(mask);
		return true;
	}
}

bool Farkle::AskPlayerBank() {
	while (true) {
		std::cout << "점수를 확정하시겠습니까? (1: 확정, 0: 계속 굴리기): ";
		int answer = 0;
		if (!ConsoleInput::ReadInteger(answer)) {
			inputClosed = true;
			return false;
		}
		if (answer == 0)
			return false;
		if (answer == 1) {
			if (CanBank())
				return true;
			std::cout << "처음 확정은 이번 턴 점수가 " << kEntryScore << "점 이상이어야 합니다.\n";
			continue;
		}
		std::cout << "0 또는 1을 입력해주세요.\n";
	}
}

bool Farkle::ComputerWantsBank() const {
	if (!CanBank())
		return false;
	return turnScore >= 500 || (turnScore >= 300 && RemainingCount() <= 3);
}

bool Farkle::CanBank() const {
	const bool entered = isPlayerTurn ? playerEntered : computerEntered;
	return entered || turnScore >= kEntryScore;
}

void Farkle::SelectComputerDice() {
	const int unheld = UnheldMask();
	int bestMask = 0;
	int bestScore = 0;
	for (int mask = unheld; mask > 0; mask = (mask - 1) & unheld) {
		const std::vector<int> values = ValuesOf(mask);
		const int score = ScoreValues(values);
		if (score > bestScore && IsValidSelection(values)) {
			bestMask = mask;
			bestScore = score;
		}
	}

	std::cout << "컴퓨터가 보관한 주사위:";
	for (std::size_t i = 0; i < dices.size(); ++i) {
		if (bestMask & (1 << i))
			std::cout << ' ' << i + 1 << "번";
	}
	std::cout << '\n';

	CommitSelection(bestMask);
}

void Farkle::CommitSelection(int mask) {
	const int gained = ScoreValues(ValuesOf(mask));
	turnScore += gained;
	for (std::size_t i = 0; i < held.size(); ++i) {
		if (mask & (1 << i))
			held[i] = true;
	}
	std::cout << "보관한 점수: +" << gained << "점\n";
}

void Farkle::AddTurnScoreToTotal() {
	if (isPlayerTurn) {
		playerTotal += turnScore;
		playerEntered = true;
	}
	else {
		computerTotal += turnScore;
		computerEntered = true;
	}

	std::cout << "\n이번 턴 점수 " << turnScore << "점을 확정했습니다.\n";
	turnScore = 0;
	std::this_thread::sleep_for(std::chrono::seconds(2));
}

int Farkle::UnheldMask() const {
	int mask = 0;
	for (std::size_t i = 0; i < held.size(); ++i) {
		if (!held[i])
			mask |= 1 << i;
	}
	return mask;
}

int Farkle::RemainingCount() const {
	int count = 0;
	for (bool isHeld : held) {
		if (!isHeld)
			++count;
	}
	return count;
}

std::vector<int> Farkle::ValuesOf(int mask) const {
	std::vector<int> values;
	for (std::size_t i = 0; i < dices.size(); ++i) {
		if (mask & (1 << i))
			values.push_back(dices[i]->GetValue());
	}
	return values;
}
