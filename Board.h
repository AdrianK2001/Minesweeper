#pragma once
#include <vector>
#include "Cell.h"


class Board {
    public:
        Board(int rows, int cols, int mines);
        bool reveal(int r, int c);
        void toggle_mark(int r, int c);
        bool is_revealed(int r, int c) const;
        bool is_marked(int r, int c) const;
        bool is_mine(int r, int c) const;
        int adjacent(int r, int c) const;
        void reveal_all_mines();
        bool all_clear_revealed() const;
        void display(bool show_indices = true) const;
        int rows() const;
        int cols() const;


    private:
        int rows_, cols_, mines_;
        int remain_to_reveal_;
        std::vector<std::vector<Cell>> grid_;


        bool in_bounds(int r, int c) const;
        void place_mines();
        void compute_adjacency();
        void flood_reveal(int r, int c);
};