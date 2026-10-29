#include "Dice.h"

Dice::Dice(int num) : num(num) {}

int Dice::Roll() {
    std::uniform_int_distribution<int> distribution{ 1, num };
    return distribution(engine);
}

std::mt19937 Dice::engine{
    std::random_device{}()
};
