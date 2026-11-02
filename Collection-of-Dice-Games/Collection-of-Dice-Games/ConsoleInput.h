#pragma once

#include <iostream>
#include <sstream>
#include <string>

namespace ConsoleInput {
    inline bool ReadInteger(int& value) {
        std::string line;
        while (std::getline(std::cin, line)) {
            std::istringstream stream(line);
            int number = 0;
            char extra;
            if ((stream >> number) && !(stream >> extra)) {
                value = number;
                return true;
            }
            std::cout << "잘못된 입력입니다. 정수를 한 개 입력해주세요.\n";
        }
        return false;
    }

    inline bool WaitForRoll() {
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "/roll") return true;
            std::cout << "잘못된 입력입니다. /roll을 입력해 주사위를 굴려주세요.\n";
        }
        return false;
    }
}
