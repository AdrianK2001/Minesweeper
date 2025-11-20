#pragma once

struct Cell {
    bool mine = false;
    bool revealed = false;
    bool marked = false;
    int adjacent = 0;
};