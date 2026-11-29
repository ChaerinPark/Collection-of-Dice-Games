//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include <iostream>


class Game {

public:
	Game() = default;
	virtual ~Game() = default;
	virtual void GameLoop() {
		GameSet();
		GamePlay();
		GameEnd();
	}

	void ClearConsole() {
		std::cout << "\x1b[2J\x1b[H";
	}

	virtual void PrintGameRules() = 0;

private:
	virtual void GameSet() = 0;
	virtual void GamePlay() = 0;
	virtual void GameEnd() = 0;
};