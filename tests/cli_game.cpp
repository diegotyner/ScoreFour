#include "board.h"
#include <iostream>
#include <sstream>

using namespace std;

const char* result_name(MoveResult r) {

    switch (r) {
        case MoveResult::Invalid: return "INVALID";
        case MoveResult::Placed:  return "placed";
        case MoveResult::Scored:  return "SCORED";
        case MoveResult::BoardFull:    return "DRAW";
    }
    return "?";
}


int main() {
    Board b;
    Player current = Player::One;

    cout << "Score4 CLI — enter moves as: x y  (0-3 each). 'q' to quit.\n";

    while (true) {
        print_board(b);
        cout << (current == Player::One ? "P1 (X)" : "P2 (O)") << " move: ";

        string line;
        if (!getline(cin, line) || line == "q") break;


        istringstream iss(line);
        int x, y;
        if (!(iss >> x >> y)) {
            cout << "couldn't parse, try again (e.g. '1 2')\n";
            continue;
        }

        MoveOutcome outcome = try_move(b, x, y, current);
        cout << "-> " << result_name(outcome.result);

        if (outcome.result == MoveResult::Scored)
            cout << " (" << (int)outcome.lines_completed << " line(s))";
        cout << "\n";

        if (outcome.result == MoveResult::Invalid)
            continue; // don't consume the turn on an invalid move

        if (outcome.result == MoveResult::Scored) {

            print_board(b);
            cout << (current == Player::One ? "P1" : "P2") << " scored "

                 << (int)outcome.lines_completed << " line(s)! Game over.\n";
            break;
        }
        if (outcome.result == MoveResult::BoardFull) {
            print_board(b);
            cout << "Draw!\n";
            break;
        }


        current = (current == Player::One) ? Player::Two : Player::One;
    }
    return 0;
}
