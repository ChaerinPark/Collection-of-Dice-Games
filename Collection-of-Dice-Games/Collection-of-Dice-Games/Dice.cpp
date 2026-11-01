//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#include "Dice.h"

#include <iostream>

Dice::Dice(int num) : num(num) {}

std::mt19937 Dice::engine{ std::random_device{}() };

void Dice::Roll() {
    std::uniform_int_distribution<int> distribution{ 1, num };
    value = distribution(engine);
}

void Dice::DrawDice() const {
    for (int row = 0; row < 5; ++row) {
        std::cout << GetDrawingLine(row) << '\n';
    }
}


std::string Dice::GetDrawingLine(int row) const {
    if (row < 0 || row >= 5) {
        return "";
    }

    if (row == 0 || row == 4) {
        return "+-------+";
    }

    if (num > 6) {
        if (row != 2) {
            return "|       |";
        }

        std::string text = std::to_string(value);
        std::size_t padding = text.size() < 7 ? 7 - text.size() : 0;
        std::size_t left = padding / 2;

        return "|" + std::string(left, ' ') + text
            + std::string(padding - left, ' ') + "|";
    }

    const char* faces[6][3] = {
        { "     ", "  o  ", "     " },
        { "o    ", "     ", "    o" },
        { "o    ", "  o  ", "    o" },
        { "o   o", "     ", "o   o" },
        { "o   o", "  o  ", "o   o" },
        { "o   o", "o   o", "o   o" }
    };

    return std::string("| ") + faces[value - 1][row - 1] + " |";
}

