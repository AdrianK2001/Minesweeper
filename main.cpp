#include "Game.h"
#include <iostream>

int main() {
    int rows = 9;
    int cols = 9;
    int mines = 10;

    std::cout << "\nWelcome to minesweeper!" << std::endl;

    Game game(rows, cols, mines);
    game.run();

    return 0;
}