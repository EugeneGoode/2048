#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Game.h"
#include "Utils.h"

int main() {
    srand(time(0));

    Game game;
    game.score = 0;
    game.size = 4;
    game.board = std::vector<std::vector<int>>(game.size, std::vector<int>(game.size, 0));
    game.addTiles();
    game.addTiles();

    while (true) {
        system("cls");
        game.PrintBoard();

        if (game.isGameOver()) {
            break;
        }

        Direction input = Utils::getInput();
        if (input == NONE) continue;

        game.sendToShifter(input);
    }

    std::cout << std::endl;
    system("pause");
}