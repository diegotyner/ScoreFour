
# Architecture

3D Connect Four (Score Four) played on a 4×4×4 grid: a stateless C++ engine runs the rules and the AI, and a Go server owns all game state and connections.

## Components

| Component | Language | Owns |
|---|---|---|
| Engine (library) | C++ | Rules + AI. Pure functions over bitboards. No I/O. |
| Engine server | C++ | Thin IPC adapter: listens on the Unix socket, decodes the request, calls the engine, encodes the response. No game logic. |
| Server | Go | Game state, connections, matchmaking, reconnects, scoring. |
| Frontend | JS | UI only. Talks to Go over WebSocket/HTTP. |

```
JS client <-> Go server <-> (Unix domain socket, later gRPC migration planned) <-> C++ engine server -> engine library
```

- The engine and the engine server are separate CMake targets: `engine` is a library, `engine-server` is an executable that links it. Tests link `engine` directly.
- The engine server is stateless like the engine, so it can handle connections concurrently (one thread per connection; Go keeps a small connection pool). A single-threaded loop is acceptable for v1.
- The gRPC upgrade replaces only the engine server and the Go call site.

## State ownership (the core rule)

- **Go is the only source of truth.** Every active game, each player's running line total, whose turn it is, and who is connected all live in Go.
- **The C++ engine is stateless.** State goes in and a move or result comes out. No persistence, networking, players or sessions. This makes it easy to test and safe to call concurrently.
- **Every move goes through C++.** Go never re-checks the rules itself, so the rules live in one place.

## Board representation

- 4×4×4 = 64 cells, so each player's pieces fit in one `uint64` bitboard (`player1_bits`, `player2_bits`).
- 16 columns (pegs), indexed 0–15. Pieces stack with gravity.
- The engine does move validation, line detection and alpha-beta search (move ordering plus an eval function).

## Scoring

- C++ reports `lines_completed` for one move only. It never sees running totals.
- Go adds that to the mover's total. **The first player to reach 4 total lines wins**, and the game ends the moment a total reaches 4, even if it jumps past (e.g. 2 → 5).

## IPC: v1 uses a Unix domain socket (gRPC is a later upgrade)

Fixed-size little-endian binary messages with no length prefix. The engine is one long-running process.

**EngineRequest (20 bytes)**

| Field | Type | Offset | Notes |
|---|---|---|---|
| `type` | uint8 | 0 | 0 = VALIDATE_MOVE, 1 = GET_AI_MOVE |
| `player1_bits` | uint64 | 1 | |
| `player2_bits` | uint64 | 9 | |
| `next_player` | uint8 | 17 | 0 or 1 |
| `column` | uint8 | 18 | 0–15; send 0 for GET_AI_MOVE |
| `search_depth` | uint8 | 19 | send 0 for VALIDATE_MOVE |

**EngineResponse (19 bytes)**

| Field | Type | Offset | Notes |
|---|---|---|---|
| `outcome` | uint8 | 0 | 0=OK, 1=INVALID, 2=BOARDFULL, 3=SCORED_P1, 4=SCORED_P2 |
| `player1_bits` | uint64 | 1 | resulting state |
| `player2_bits` | uint64 | 9 | resulting state |
| `column_played` | uint8 | 17 | the column played (echoed, or chosen by the AI) |
| `lines_completed` | uint8 | 18 | 0 unless SCORED_* (or BOARDFULL) |

The message format is fixed. Moving to gRPC should change only the Go call site and the C++ server loop.

## Move flow

1. The client sends a move to Go.
2. Go sends VALIDATE_MOVE with the current bitboards to C++.
3. C++ returns the outcome and the new bitboards.
4. Go stores the new state, updates the totals, checks for 4, and pushes the update to both clients.
5. In an AI game, Go then sends GET_AI_MOVE and repeats steps 3–4.

## Deployment

Oracle Cloud ARM VM, so the engine must build for ARM64.

## Done criteria

- [ ] Two players play a full game through the frontend
- [ ] A player can play against the AI
- [ ] Disconnects and reconnects don't corrupt game state
- [ ] Deployed and playable live
- [ ] (Stretch) IPC upgraded to gRPC
