#pragma once

#include <cstdint>


enum class Player: uint8_t { One = 0, Two = 1 };

// A Board is two independent bitboards, one per player.
// A cell is empty if neither player's bit is set.
struct Board {
    uint64_t player1 = 0;
    uint64_t player2 = 0;
};


// Attempts to drop a piece for `player` into column (x, y).
// Returns false if the column is full or (x, y) is out of range.
enum class MoveResult { Invalid, Placed, Win };
MoveResult try_move(Board& b, uint8_t x, uint8_t y, Player player);

// Returns true if `player` has a winning line on the board.
bool check_win(const Board& b, Player player, uint8_t last_offset);

// Prints the board as 4 horizontal grids
void print_board(const Board& b);
