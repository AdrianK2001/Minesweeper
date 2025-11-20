#include "Game.h"
#include <iostream>

Game::Game(int rows, int cols, int mines)
    : board_(std::make_unique<Board>(rows, cols, mines)) {}

void Game::print_instructions() const {
    std::cout << "\nKommandon:\n";
    std::cout << " R (x y)  - Visa ruta (row= x, col= y)\n";
    std::cout << " M (x y)  - Markera ruta\n";
    std::cout << " Q      - Avsluta\n\n";
}

void Game::run() {
    bool running = true;

    while (running) {
        board_->display();
        print_instructions();

        std::cout << "Ange kommando: ";
        char cmd;
        std::cin >> cmd;

        switch (cmd) {
            case 'R':
            case 'r': handle_reveal(); break;
            case 'M':
            case 'm': handle_mark(); break;
            case 'Q':
            case 'q': running = false; break;
        }

        if (board_->all_clear_revealed()) {
            std::cout << "\nGrattis! Du vann spelet!\n";
            board_->display();
            return;
        }
    }

    std::cout << "\nSpelet avslutades." << std::endl;
}

void Game::handle_reveal() {
    int r, c;
    std::cout << "Rad och kolumn: ";
    std::cin >> r >> c;

    bool hit_mine = board_->reveal(r, c);

    if (hit_mine) {
    std::cout << "\nBOOM! Du träffade en mina... Förlust!\n";
        board_->reveal_all_mines();
        board_->display();
        exit(0);
    }
}

void Game::handle_mark() {
    int r, c;
    std::cout << "Rad och kolumn: ";
    std::cin >> r >> c;
    board_->toggle_mark(r, c);
}