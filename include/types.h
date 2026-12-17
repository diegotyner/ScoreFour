#pragma once
#include <cstdint>

enum class Player : uint8_t { One = 0, Two = 1 };

// A Board is two independent bitboards, one per player.
// A cell is empty if neither player's bit is set.
struct Board {

    uint64_t player1 = 0;
    uint64_t player2 = 0;
};

// Axis convention: x, y = floor coordinates (the "column" you drop into)
//                  z    = height / gravity axis (0 = bottom, 3 = top)
inline uint8_t offset_from_xyz(int x, int y, int z) {
    return x + y * 4 + z * 16;
}

// column = x + 4*y (gravity acts only along z, so a move is fully
// specified by which of the 16 columns you drop into)

inline uint8_t xy_to_column(uint8_t x, uint8_t y) { return x + 4 * y; }
inline void column_to_xy(uint8_t col, uint8_t& x, uint8_t& y) { x = col % 4; y = col / 4; }
