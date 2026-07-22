#include "board.h"

#include <cassert>

int main() {
    Board b;
    assert(b.player1 == 0);
    assert(b.player2 == 0);
    return 0;
}
