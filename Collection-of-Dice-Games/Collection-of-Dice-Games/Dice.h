//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include <random>
#include <stdexcept>
#include <string>


class Dice {
public:
    explicit Dice(int num);
    void Roll();
    int GetValue() const { return value; }
    void DrawDice() const;
    std::string GetDrawingLine(int row) const;

private:
    int num;
    int value = 1;
    static std::mt19937 engine;
};