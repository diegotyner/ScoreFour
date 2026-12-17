# AGENTS.md

ScoreFour: a 3D Connect Four (4×4×4) engine in C++17, written as a project for learning C++.

**Read `docs/ARCHITECTURE.md` first.** It's the source of truth for the whole system. This repo is the stateless C++ engine (rules + AI). A separate Go server owns all game state, connections and running scores, and talks to the engine over a Unix domain socket using the binary protocol defined there. The engine must never track game state or players, and must build for ARM64.

## Build & run

```sh
cmake -B build -S .        # configure (writes compile_commands.json for clangd)
cmake --build build        # build all targets
cmake --build build --target mytest   # build a single target
```

Targets (all defined in `CMakeLists.txt`; each one lists its own sources):
- `myexec` — `src/main.cpp`, currently a stub that prints an empty board.
- `cli_game` — `tests/cli_game.cpp`, a throwaway harness for seeing the board in the terminal (`./build/cli_game`, moves are `x y`, `q` quits). It doesn't reflect the real engine or the game rules, so don't review it or keep it in sync.
- `mytest` — `tests/test_l1.cpp`, tests written with plain `assert`. Run it with `./build/mytest`; exit code 0 means it passed. There is no CTest or test framework. Asserts do nothing under `NDEBUG`, so don't run the tests from a Release build.

When you add a `.cpp` file, add it by hand to every executable that needs it. For example, `src/protocol.cpp` isn't linked into any target yet.

## Architecture

**Board representation (`include/types.h`).** A `Board` holds two `uint64_t` bitboards, one per player. A cell is empty when neither bit is set. Bit index = `offset_from_xyz(x, y, z) = x + 4y + 16z`.
- x and y are floor coordinates, and z is the gravity axis (0 = bottom).
- A move only needs a *column* (`x + 4y`, 0–15). Gravity decides z.
- Keep this axis convention consistent everywhere: board logic, printing, and the protocol all depend on it.

**Game logic (`src/board.cpp`).**
- `try_move` drops a piece into the lowest free z of a column and returns a `MoveOutcome`: `Invalid` / `Placed` / `Scored` / `BoardFull`, plus a line count. One move can complete several lines at once.
- The engine never decides a win or a draw. The rule is first to 4 *total* lines, and Go tracks the totals. When a move fills the board, `BoardFull` takes precedence over `Scored`, but `lines_completed` is still filled in, because the last move can still win.
- Win detection uses a lazily built static table, `get_lines_through()`. It maps each of the 64 cells to the 4-in-a-row bitmasks that pass through that cell. The table is generated from 13 canonical directions, and `dir_is_valid` restricts start positions so each line is generated exactly once.
- `count_completed_lines` only checks the lines through the last move.

**Engine IPC protocol (`include/protocol.h`, `src/protocol.cpp`, in progress).** The wire format (20-byte request, 19-byte response, little-endian, no length prefix) is specified in `docs/ARCHITECTURE.md`. Change the code and the doc together.
- The u64 fields are copied with `memcpy`, which assumes a little-endian host. That's fine for x86_64 and ARM64.
- `REQUEST_SIZE` / `RESPONSE_SIZE` must stay in sync with the serializers.
- `RequestType::GetAIMove` and `search_depth` refer to an AI search that doesn't exist yet.
- The planned CMake layout is an `engine` library, an `engine-server` executable that links it, and tests that link `engine`. This isn't done yet.

The protocol and the board logic use different types for the same ideas. The protocol uses its own `Outcome` enum (with `ScoredP1`/`ScoredP2`) and a raw `uint8_t` player (the wire format uses 1/2, while `Player` is 0/1), while board logic uses `MoveResult` and `Player`. Code that connects the two has to translate between them.

## Style

`.clang-format` is Google-based with 80 columns and a 2-space indent. However, the existing code uses 4-space indentation and has never been run through clang-format. Match the style of the surrounding code, and don't reformat whole files unless asked.
