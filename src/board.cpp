#include "board.h"

#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

// offset_from_xyz(x,y,z) lives in types.h
// Axis convention: x, y = floor coordinates (the "column" you drop into)
//                  z    = height / gravity axis (0 = bottom, 3 = top)

MoveOutcome try_move(Board& b, uint8_t x, uint8_t y, Player player) {
    if (x>= 4 || y >= 4) return {MoveResult::Invalid, 0};

    uint64_t occupancy_board = b.player1 | b.player2;
    uint8_t z = 0;
    while (z < 4 && (occupancy_board & (1ULL << offset_from_xyz(x, y, z))))
        z++;

    if (z >= 4)
        return {MoveResult::Invalid, 0};

    uint64_t& board = (player == Player::One) ? b.player1 : b.player2;
    uint8_t current_move_offset = offset_from_xyz(x, y, z);
    board |= 1ULL << current_move_offset;

    uint8_t lines = count_completed_lines(b, player, current_move_offset);
    // board full (all 64 cells occupied) => return BoardFull and let server handle final game state (draw or won?)
    if ((b.player1 | b.player2) == ~0ULL)
        return {MoveResult::BoardFull, lines};

    MoveResult result = (lines > 0 ) ? MoveResult::Scored : MoveResult::Placed;
    return {result, lines};
}

// Positive dirs that can create a connect four
const int dirs[13][3] = {
    {1,0,0}, {0,1,0}, {0,0,1},
    {1,1,0}, {1,-1,0}, {1,0,1}, {1,0,-1}, {0,1,1}, {0,1,-1},
    {1,1,1}, {1,1,-1}, {1,-1,1}, {1,-1,-1}
};
bool dir_is_valid(uint8_t x, uint8_t y, uint8_t z, uint8_t dir_to_check) {
    if (dir_to_check >= 13)
        return false;

    auto [dx, dy, dz] = dirs[dir_to_check];
    // if a line is changing direction, it has to start on either first or last of that row
    auto ok = [](int d, int start) {
        if (d == 1)  return start == 0;
        if (d == -1) return start == 3;
        return true;
    };
    return ok(dx, x) && ok(dy, y) && ok(dz, z);
}
// Returns basically a map from coordinate offset, to the list of victory bitmasks through that position
const vector<vector<uint64_t>>& get_lines_through() {
    static vector<vector<uint64_t>> lines_through = []{
        vector<vector<uint64_t>> result(64);
        // Populate result
        for (uint x = 0; x < 4; x++) {
        for (uint y = 0; y < 4; y++) {
        for (uint z = 0; z < 4; z++) {
            // check that entire connect four is valid
            for (int i =0; i<13; i++) {
                if (!dir_is_valid(x, y, z, i))
                    continue;
                auto [dx, dy, dz] = dirs[i];
                uint64_t curmask = 0;

                // Build the mask using each of the positions
                for (int j = 0; j < 4; j++) {
                    int cx = x + j*dx;
                    int cy = y + j*dy;
                    int cz = z + j*dz;
                    curmask |= 1ULL << offset_from_xyz(cx, cy, cz);
                }

                // Push the mask to each of the indices
                for (int j = 0; j < 4; j++) {
                    int cx = x + j*dx;
                    int cy = y + j*dy;
                    int cz = z + j*dz;
                    result[offset_from_xyz(cx, cy, cz)].push_back(curmask);
                }
            }
        }}}
        return result;
    }();
    return lines_through;
}

uint8_t count_completed_lines(const Board& b, Player player, uint8_t last_offset) {
    uint64_t board = (player == Player::One) ? b.player1 : b.player2;
    auto& lines_through = get_lines_through();
    uint8_t count = 0;
    for (uint64_t line : lines_through[last_offset]) {
        if ((board & line) == line)
            count++;
    }
    return count;
}

char cell_char(const Board& b, int x, int y, int z) {
    uint64_t mask = 1ULL << offset_from_xyz(x, y, z);
    if (b.player1 & mask) return 'X';
    if (b.player2 & mask) return 'O';
    return '_';
}

void print_board(const Board& b) {
    // Panels are z-slices (z = gravity/height axis in this codebase).
    for (int z = 0; z < 4; z++) {
        cout << "z=" << z << "\t";
    }
    cout << "\n";
    for (int y = 3; y >= 0; y--) {
        for (int z = 0; z < 4; z++) {
            for (int x = 0; x < 4; x++) {
                cout << cell_char(b, x, y, z);
            }
            cout << "\t";
        }
        cout << "\n";
    }
}
