#pragma once
#include <memory>
#include "Board.h"

class Game {
public:
    Game(int rows, int cols, int mines);
    void run();

private:
    std::unique_ptr<Board> board_;

    void print_instructions() const;
    void handle_reveal();
    void handle_mark();
};
