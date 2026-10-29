#pragma once

#include <random>
#include <stdexcept>


class Dice {
public:
	Dice(int num);
	int Roll();

private:
	int num; //1d(num) 주사위의 가장 큰 눈 수
	static std::mt19937 engine;	//난수 생성용 엔진 (static)
};