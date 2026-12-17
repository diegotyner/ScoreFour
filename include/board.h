#pragma once
#include <cstdint>
#include "types.h"

// No "Draw" state, that's a game state level concern
// Only board full - edge case where last move draws but also wins
enum class MoveResult : uint8_t { Invalid, Placed, Scored, BoardFull };

struct MoveOutcome {
    MoveResult result;
    uint8_t lines_completed; // 0 unless result == Scored || BoardFull
};

MoveOutcome try_move(Board& b, uint8_t x, uint8_t y, Player player);
uint8_t count_completed_lines(const Board& b, Player player, uint8_t last_offset);
void print_board(const Board& b);
