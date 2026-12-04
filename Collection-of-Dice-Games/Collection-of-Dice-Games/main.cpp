#include "ConsoleInput.h"
#include "Game.h"
#include "YachtDice.h"
#include "HighNumber.h"
#include "ShutTheBox.h"
#include "Farkle.h"
#include "LiarsDice.h"

#include <array>
#include <iostream>

int main() {
    std::array<Game*, 5> games = { new HighNumber(), new YachtDice(), new ShutTheBox(), new Farkle(), new LiarsDice() };

    while (true) {
        std::cout << "\n=== Collection of Dice Games ===\n\n"
            << "게임을 선택하세요:\n"
            << "1. High Number\n"
            << "2. Yacht Dice\n"
            << "3. Shut the Box\n"
            << "4. Farkle\n"
            << "5. Liars Dice\n"
            << "0. 프로그램 종료\n"
            << "\n게임 번호: ";

        int choice = 0;
        if (!ConsoleInput::ReadInteger(choice))
            break;
        if (choice == 0)
            break;
        if (choice < 1 || choice > static_cast<int>(games.size())) {
            std::cout << "잘못된 입력입니다. 번호를 다시 확인해주세요.\n";
            continue;
        }

        games[choice - 1]->GameLoop();
    }

    for (Game* game : games)
        delete game;
    return 0;
}
