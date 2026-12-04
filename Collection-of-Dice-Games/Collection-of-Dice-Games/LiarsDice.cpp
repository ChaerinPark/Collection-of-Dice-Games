//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "LiarsDice.h"
#include "ConsoleInput.h"

#include <chrono>
#include <cmath>
#include <iostream>
#include <thread>

namespace {
	constexpr int kStartDiceCount = 5;
	constexpr int kFaceMax = 6;
	// 주사위 한 개가 특정 눈일 확률
	constexpr double kFaceChance = 1.0 / 6.0;
	// 컴퓨터는 다음 베팅이 참일 확률이 이 값 이상일 때만 베팅한다.
	constexpr double kRaiseThreshold = 0.5;

	// 조합 수 C(n, k)를 계산한다.
	double Combination(int n, int k) {
		double result = 1.0;
		for (int i = 1; i <= k; ++i)
			result = result * (n - k + i) / i;
		return result;
	}

	// 숨겨진 주사위 hiddenCount개 중 눈이 need개 이상 나올 확률 (이항분포)
	double ProbabilityAtLeast(int hiddenCount, int need) {
		if (need <= 0)
			return 1.0;
		if (need > hiddenCount)
			return 0.0;

		double probability = 0.0;
		for (int k = need; k <= hiddenCount; ++k) {
			probability += Combination(hiddenCount, k)
				* std::pow(kFaceChance, k)
				* std::pow(1.0 - kFaceChance, hiddenCount - k);
		}
		return probability;
	}

	// 앞쪽 count개 주사위 중 face 눈의 개수를 센다.
	int CountFace(const std::array<Dice*, 5>& dices, int count, int face) {
		int result = 0;
		for (int i = 0; i < count; ++i) {
			if (dices[i]->GetValue() == face)
				++result;
		}
		return result;
	}

	// 앞쪽 count개 주사위를 눈이 보이도록 그린다.
	void DrawDiceRow(const std::array<Dice*, 5>& dices, int count) {
		for (int row = 0; row < 5; ++row) {
			for (int i = 0; i < count; ++i)
				std::cout << dices[i]->GetDrawingLine(row) << "  ";
			std::cout << '\n';
		}
	}

	// 색상 제어 문자열. 공개된 컴퓨터 주사위의 정답/오답 표시에 사용한다.
	constexpr const char* kColorGreen = "\x1b[32m";
	constexpr const char* kColorRed = "\x1b[31m";
	constexpr const char* kColorReset = "\x1b[0m";

	// count개 주사위를 눈이 보이지 않게 그린다. 주사위 상자 모양은 실제 주사위와 같고, 가운데에 ?만 적는다.
	void DrawHiddenDiceRow(int count) {
		for (int row = 0; row < 5; ++row) {
			for (int i = 0; i < count; ++i) {
				if (row == 0 || row == 4)
					std::cout << "+-------+  ";
				else if (row == 2)
					std::cout << "|   ?   |  ";
				else
					std::cout << "|       |  ";
			}
			std::cout << '\n';
		}
	}

	// 공개된 컴퓨터 주사위를 그린다. 베팅 눈과 같은 주사위(정답)는 초록색, 다른 주사위(오답)는 빨간색으로 그린다.
	void DrawRevealedDiceRow(const std::array<Dice*, 5>& dices, int count, int bidFace) {
		for (int row = 0; row < 5; ++row) {
			for (int i = 0; i < count; ++i) {
				// 주사위 눈이 베팅 눈과 같으면 베팅을 맞힌 주사위이므로 초록색으로 표시한다.
				if (dices[i]->GetValue() == bidFace)
					std::cout << kColorGreen;
				else
					std::cout << kColorRed;
				std::cout << dices[i]->GetDrawingLine(row) << kColorReset << "  ";
			}
			std::cout << '\n';
		}
	}
}


// ------ Public -------


LiarsDice::LiarsDice() {
	// 플레이어와 컴퓨터가 각자 주사위 5개를 가진다.
	for (Dice*& dice : playerDices)
		dice = new Dice(kFaceMax);
	for (Dice*& dice : computerDices)
		dice = new Dice(kFaceMax);
}

LiarsDice::~LiarsDice() {
	for (Dice* dice : playerDices)
		delete dice;
	for (Dice* dice : computerDices)
		delete dice;
}

// 게임 루프: 규칙 출력 → 준비 → 진행 → 종료 순서로 실행한다.
void LiarsDice::GameLoop() {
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

void LiarsDice::PrintGameRules() {
	std::cout
		<< "=== Liar's Dice ===\n"
		<< "각자 주사위 5개를 숨기고 굴립니다. 상대의 주사위는 볼 수 없습니다.\n"
		<< "차례마다 양쪽 전체 주사위 중 '눈 X가 N개 이상 있다'고 베팅하거나, 이전 베팅을 '거짓말쟁이!'라고 도전합니다.\n"
		<< "베팅은 이전 베팅보다 수량이 많거나, 수량이 같으면 눈이 커야 합니다.\n"
		<< "도전하면 모든 주사위를 공개합니다.\n"
		<< " - 실제 개수가 베팅 이상이면 베팅이 맞은 것이므로 도전자가 주사위 1개를 잃습니다.\n"
		<< " - 실제 개수가 베팅보다 적으면 베팅이 틀린 것이므로 베팅자가 주사위 1개를 잃습니다.\n"
		<< "라운드가 끝나면 남은 주사위를 다시 굴리고, 주사위를 잃은 쪽이 다음 라운드를 시작합니다.\n"
		<< "주사위를 모두 잃으면 탈락하며, 마지막까지 남은 쪽이 승리합니다.\n"
		<< "간략화를 위해 1은 와일드로 취급하지 않습니다.\n\n";
}


// ------ Private -------


// 주사위 수를 초기화하고 선공을 정한다.
void LiarsDice::GameSet() {
	ClearConsole();
	std::cout << "\n게임을 시작합니다.\n";

	playerCount = kStartDiceCount;
	computerCount = kStartDiceCount;
	playAgain = false;
	inputClosed = false;

	DecideFirstPlayer();
}

// 게임이 끝날 때까지 라운드를 반복한다.
void LiarsDice::GamePlay() {
	while (!inputClosed && !IsGameOver())
		PlayRound();
}

// 승자를 발표하고 재시작 여부를 묻는다.
void LiarsDice::GameEnd() {
	playAgain = false;
	if (inputClosed)
		return;

	std::cout << "\n=== 게임 종료 ===\n";
	if (playerCount > 0)
		std::cout << "플레이어 승리!\n";
	else
		std::cout << "컴퓨터 승리!\n";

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

// 양쪽이 주사위를 굴려 높은 눈이 먼저 시작한다. 동점이면 다시 굴린다.
void LiarsDice::DecideFirstPlayer() {
	std::cout << "\n=== 선공 결정 ===\n/roll을 입력해 주사위를 굴려주세요.\n";
	Dice dice(kFaceMax);
	int playerRoll = 0;
	int computerRoll = 0;
	do {
		if (!ConsoleInput::WaitForRoll()) {
			inputClosed = true;
			return;
		}
		dice.Roll();
		playerRoll = dice.GetValue();
		std::cout << "플레이어: " << playerRoll << '\n';

		std::cout << "컴퓨터가 주사위를 굴리는 중입니다...\n" << std::flush;
		std::this_thread::sleep_for(std::chrono::seconds(2));
		dice.Roll();
		computerRoll = dice.GetValue();
		std::cout << "컴퓨터: " << computerRoll << '\n';

		if (playerRoll == computerRoll)
			std::cout << "동점이므로 다시 굴립니다.\n/roll을 입력해 주세요.\n";
	} while (playerRoll == computerRoll);

	playerTurn = playerRoll > computerRoll;
	if (playerTurn)
		std::cout << "\n플레이어 선공\n";
	else
		std::cout << "\n컴퓨터 선공\n";
	std::this_thread::sleep_for(std::chrono::seconds(1));
}

// 한 라운드: 주사위 굴리기 → 베팅과 도전을 번갈아 진행 → 도전이 나오면 공개 후 판정
void LiarsDice::PlayRound() {
	StartRound();
	if (inputClosed)
		return;

	bool challenged = false;
	while (!challenged) {
		if (playerTurn)
			challenged = PlayerTurn();
		else
			challenged = ComputerTurn();

		if (inputClosed)
			return;
		// 도전하면 playerTurn은 도전자를 가리킨 채로 남겨 판정에 사용한다.
		if (!challenged)
			playerTurn = !playerTurn;
	}
	ResolveChallenge();
}

// 라운드 준비: 베팅을 초기화하고, 플레이어가 /roll을 입력하면 양쪽 주사위를 굴린다.
void LiarsDice::StartRound() {
	hasBid = false;
	bidQuantity = 0;
	bidFace = 0;

	std::cout << "\n=== 새 라운드 ===\n/roll을 입력해 주사위를 굴려주세요.\n";
	if (!ConsoleInput::WaitForRoll()) {
		inputClosed = true;
		return;
	}
	RollAllDices();
}

// 양쪽이 가진 주사위를 모두 굴린다.
void LiarsDice::RollAllDices() {
	for (int i = 0; i < playerCount; ++i)
		playerDices[i]->Roll();
	for (int i = 0; i < computerCount; ++i)
		computerDices[i]->Roll();
}

// 플레이어 차례: 라운드의 첫 행동은 반드시 베팅이므로 메뉴 없이 바로 입력받는다.
// 그 이후에는 1번은 더 높은 베팅, 2번은 이전 베팅에 대한 도전이다. 도전하면 true를 반환한다.
bool LiarsDice::PlayerTurn() {
	DrawTurnScreen();
	if (!hasBid) {
		InputPlayerBid();
		return false;
	}

	while (true) {
		std::cout << "1: 더 높은 베팅   2: 거짓말쟁이!\n";
		std::cout << "선택: ";

		int choice = 0;
		if (!ConsoleInput::ReadInteger(choice)) {
			inputClosed = true;
			return false;
		}
		if (choice == 1) {
			InputPlayerBid();
			return false;
		}
		if (choice == 2)
			return true;
		std::cout << "잘못된 선택입니다.\n";
	}
}

// 컴퓨터 차례: 확률로 가장 참일 가능성이 높은 베팅을 고르고, 그 확률이 낮으면 도전한다.
bool LiarsDice::ComputerTurn() {
	DrawTurnScreen();
	std::cout << "컴퓨터가 생각하는 중입니다...\n" << std::flush;
	std::this_thread::sleep_for(std::chrono::seconds(2));

	int quantity = 0;
	int face = 0;
	if (!hasBid) {
		ChooseOpeningBid(quantity, face);
		SetBid(quantity, face, false);
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return false;
	}

	double probability = 0.0;
	FindBestRaise(quantity, face, probability);
	if (quantity == 0 || probability < kRaiseThreshold) {
		std::cout << "컴퓨터: 거짓말쟁이!\n";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		return true;
	}

	SetBid(quantity, face, false);
	std::this_thread::sleep_for(std::chrono::seconds(2));
	return false;
}

// 플레이어가 수량과 눈을 입력한다. 유효한 베팅이 나올 때까지 반복한다.
void LiarsDice::InputPlayerBid() {
	while (true) {
		std::cout << "수량 (1~" << TotalDiceCount() << "): ";
		int quantity = 0;
		if (!ConsoleInput::ReadInteger(quantity)) {
			inputClosed = true;
			return;
		}

		std::cout << "눈 (1~" << kFaceMax << "): ";
		int face = 0;
		if (!ConsoleInput::ReadInteger(face)) {
			inputClosed = true;
			return;
		}

		if (IsValidBid(quantity, face)) {
			SetBid(quantity, face, true);
			return;
		}
		std::cout << "유효하지 않은 베팅입니다. 이전 베팅보다 수량이 많거나, 수량이 같고 눈이 커야 합니다.\n";
	}
}

// 현재 베팅을 기록하고 베팅 내용을 출력한다.
void LiarsDice::SetBid(int quantity, int face, bool byPlayer) {
	bidQuantity = quantity;
	bidFace = face;
	bidByPlayer = byPlayer;
	hasBid = true;

	if (byPlayer)
		std::cout << "플레이어의 베팅: ";
	else
		std::cout << "컴퓨터의 베팅: ";
	std::cout << "눈 " << face << "이 " << quantity << "개 이상\n";
}

// 수량과 눈이 범위 안에 있고, 이전 베팅보다 높은지 확인한다.
bool LiarsDice::IsValidBid(int quantity, int face) const {
	if (quantity < 1 || quantity > TotalDiceCount())
		return false;
	if (face < 1 || face > kFaceMax)
		return false;
	if (!hasBid)
		return true;
	if (quantity > bidQuantity)
		return true;
	return quantity == bidQuantity && face > bidFace;
}

// 이전 베팅보다 한 단계 높은 후보 중 참일 확률이 가장 높은 베팅을 찾는다.
// 눈이 더 크면 수량은 그대로, 눈이 같거나 작으면 수량을 1 올린다.
void LiarsDice::FindBestRaise(int& quantity, int& face, double& probability) const {
	quantity = 0;
	face = 0;
	probability = 0.0;

	for (int candidate = 1; candidate <= kFaceMax; ++candidate) {
		int candidateQuantity = bidQuantity;
		if (candidate <= bidFace)
			candidateQuantity = bidQuantity + 1;
		if (candidateQuantity > TotalDiceCount())
			continue;

		// 내 주사위에 있는 개수를 빼고, 상대의 숨은 주사위에서 필요한 개수가 나올 확률을 구한다.
		const int own = CountFace(computerDices, computerCount, candidate);
		const double chance = ProbabilityAtLeast(playerCount, candidateQuantity - own);
		if (chance > probability) {
			quantity = candidateQuantity;
			face = candidate;
			probability = chance;
		}
	}
}

// 선공 베팅: 내 주사위에서 가장 많이 나온 눈을, 상대 주사위의 기댓값(개수 ÷ 6)만큼 더해 부른다.
void LiarsDice::ChooseOpeningBid(int& quantity, int& face) const {
	int bestOwn = -1;
	face = 1;
	for (int candidate = 1; candidate <= kFaceMax; ++candidate) {
		const int own = CountFace(computerDices, computerCount, candidate);
		if (own > bestOwn) {
			bestOwn = own;
			face = candidate;
		}
	}

	quantity = bestOwn + playerCount / kFaceMax;
	if (quantity < 1)
		quantity = 1;
}

// 차례 화면: 내 주사위는 공개하고, 상대 주사위는 개수만 보여준다.
void LiarsDice::DrawTurnScreen() {
	ClearConsole();
	std::cout << "=== Liar's Dice ===\n"
		<< "플레이어 주사위: " << playerCount << "개   컴퓨터 주사위: " << computerCount << "개\n";

	if (hasBid) {
		std::cout << "현재 베팅: ";
		if (bidByPlayer)
			std::cout << "플레이어";
		else
			std::cout << "컴퓨터";
		std::cout << " - 눈 " << bidFace << "이 " << bidQuantity << "개 이상\n";
	}
	else {
		std::cout << "현재 베팅: 없음\n";
	}

	std::cout << "\n내 주사위:\n";
	DrawDiceRow(playerDices, playerCount);
	std::cout << "\n컴퓨터 주사위 (비공개):\n";
	DrawHiddenDiceRow(computerCount);
	std::cout << "\n";

	if (playerTurn)
		std::cout << "[플레이어의 차례]\n";
	else
		std::cout << "[컴퓨터의 차례]\n";
}

// 도전 판정: 모든 주사위를 공개해 실제 개수를 세고, 패자가 주사위 1개를 잃는다.
// 패자가 다음 라운드를 시작한다.
void LiarsDice::ResolveChallenge() {
	ClearConsole();
	std::cout << "=== 도전! 주사위 공개 ===\n";
	std::cout << "플레이어 주사위:\n";
	DrawDiceRow(playerDices, playerCount);
	std::cout << "\n컴퓨터 주사위:\n";
	DrawRevealedDiceRow(computerDices, computerCount, bidFace);

	const int actual = CountFace(playerDices, playerCount, bidFace)
		+ CountFace(computerDices, computerCount, bidFace);
	std::cout << "\n베팅: 눈 " << bidFace << "이(가) " << bidQuantity << "개 이상\n"
		<< "실제: 눈 " << bidFace << "이(가) " << actual << "개\n";

	// 도전자는 현재 차례인 쪽이다. 베팅이 맞았으면 도전자가, 틀렸으면 베팅자가 진다.
	const bool bidWasTrue = actual >= bidQuantity;
	bool loserIsPlayer = false;
	if (bidWasTrue)
		loserIsPlayer = playerTurn;
	else
		loserIsPlayer = !playerTurn;

	if (bidWasTrue)
		std::cout << "\n베팅이 맞았습니다. 도전자가 주사위 1개를 잃습니다.\n";
	else
		std::cout << "\n베팅이 틀렸습니다. 베팅자가 주사위 1개를 잃습니다.\n";

	if (loserIsPlayer) {
		--playerCount;
		std::cout << "패자: 플레이어 (남은 주사위 " << playerCount << "개)\n";
	}
	else {
		--computerCount;
		std::cout << "패자: 컴퓨터 (남은 주사위 " << computerCount << "개)\n";
	}

	playerTurn = loserIsPlayer;
	std::this_thread::sleep_for(std::chrono::seconds(3));
}

// 한쪽 주사위가 모두 없어지면 게임이 끝난다.
bool LiarsDice::IsGameOver() const {
	return playerCount == 0 || computerCount == 0;
}

// 양쪽 주사위의 합계
int LiarsDice::TotalDiceCount() const {
	return playerCount + computerCount;
}
