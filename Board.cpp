#include "Board.h"
#include <iostream>
#include <random>
#include <queue>

Board::Board(int rows, int cols, int mines)
    : rows_(rows), cols_(cols), mines_(mines), remain_to_reveal_(rows * cols - mines) {

    grid_.resize(rows, std::vector<Cell>(cols));
    place_mines();
    compute_adjacency();
}

bool Board::in_bounds(int r, int c) const {
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}

void Board::place_mines() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist_r(0, rows_ - 1);
    std::uniform_int_distribution<> dist_c(0, cols_ - 1);

    int placed = 0;
    while (placed < mines_) {
        int r = dist_r(gen);
        int c = dist_c(gen);
        if (!grid_[r][c].mine) {
            grid_[r][c].mine = true;
            placed++;
        }
    }
}

void Board::compute_adjacency() {
    const int dr[8] = {-1,-1,-1,0,0,1,1,1};
    const int dc[8] = {-1,0,1,-1,1,-1,0,1};

    for (int r = 0; r < rows_; r++) {
        for (int c = 0; c < cols_; c++) {
            if (grid_[r][c].mine) continue;

            int count = 0;
            for (int i = 0; i < 8; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];
                if (in_bounds(nr, nc) && grid_[nr][nc].mine) count++;
            }
            grid_[r][c].adjacent = count;
        }
    }
}

bool Board::reveal(int r, int c) {
    if (!in_bounds(r, c) || grid_[r][c].revealed || grid_[r][c].marked)
        return false;

    grid_[r][c].revealed = true;

    if (grid_[r][c].mine) {
        return true; // hit a mine
    }

    remain_to_reveal_--;

    if (grid_[r][c].adjacent == 0) {
        flood_reveal(r, c);
    }

    return false;
}

void Board::toggle_mark(int r, int c) {
    if (in_bounds(r, c) && !grid_[r][c].revealed) {
        grid_[r][c].marked = !grid_[r][c].marked;
    }
}

void Board::flood_reveal(int r, int c) {
    std::queue<std::pair<int,int>> q;
    q.push({r, c});

    const int dr[8] = {-1,-1,-1,0,0,1,1,1};
    const int dc[8] = {-1,0,1,-1,1,-1,0,1};

    while (!q.empty()) {
        auto [cr, cc] = q.front();
        q.pop();

        for (int i = 0; i < 8; i++) {
            int nr = cr + dr[i];
            int nc = cc + dc[i];
            if (!in_bounds(nr, nc)) continue;

            if (!grid_[nr][nc].revealed && !grid_[nr][nc].marked && !grid_[nr][nc].mine) {
                grid_[nr][nc].revealed = true;
                remain_to_reveal_--;

                if (grid_[nr][nc].adjacent == 0) {
                    q.push({nr, nc});
                }
            }
        }
    }
}

bool Board::is_revealed(int r, int c) const { return grid_[r][c].revealed; }
bool Board::is_marked(int r, int c) const { return grid_[r][c].marked; }
bool Board::is_mine(int r, int c) const { return grid_[r][c].mine; }
int Board::adjacent(int r, int c) const { return grid_[r][c].adjacent; }

bool Board::all_clear_revealed() const {
    return remain_to_reveal_ == 0;
}

void Board::reveal_all_mines() {
    for (int r = 0; r < rows_; r++) {
        for (int c = 0; c < cols_; c++) {
            if (grid_[r][c].mine) {
                grid_[r][c].revealed = true;
            }
        }
    }
}

void Board::display(bool show_indices) const {
    if (show_indices) {
        std::cout << "   ";
        for (int c = 0; c < cols_; c++) std::cout << c << " ";
        std::cout << "\n";
    }

    for (int r = 0; r < rows_; r++) {
        if (show_indices) std::cout << r << "  ";

        for (int c = 0; c < cols_; c++) {
            const Cell &cell = grid_[r][c];
            if (!cell.revealed) {
                std::cout << (cell.marked ? 'F' : '*') << ' ';
            } else if (cell.mine) {
                std::cout << 'X' << ' ';
            } else {
                std::cout << cell.adjacent << ' ';
            }
        }
        std::cout << '\n';
    }
}

int Board::rows() const { return rows_; }
int Board::cols() const { return cols_; }