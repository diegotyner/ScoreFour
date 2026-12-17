// protocol.cpp
#include "protocol.h"
#include <cstring>

static uint64_t read_u64_le(const uint8_t* p) {
    uint64_t v;
    std::memcpy(&v, p, 8); // assumes LE host (x86_64/ARM64) — see docs/ARCHITECTURE.md
    return v;
}

static void write_u64_le(uint64_t v, uint8_t* p) {
    std::memcpy(p, &v, 8);
}

EngineRequest deserialize_request(const uint8_t* buf) {
    EngineRequest req;
    req.type          = static_cast<RequestType>(buf[0]);
    req.state.player1 = read_u64_le(buf + 1);
    req.state.player2 = read_u64_le(buf + 9);
    req.next_player    = buf[17];
    req.column          = buf[18];
    req.search_depth    = buf[19];
    return req;
}

void serialize_response(const EngineResponse& resp, uint8_t* buf) {
    buf[0] = static_cast<uint8_t>(resp.outcome);
    write_u64_le(resp.resulting_state.player1, buf + 1);
    write_u64_le(resp.resulting_state.player2, buf + 9);
    buf[17] = resp.column_played;
    buf[18] = resp.lines_completed;
}
