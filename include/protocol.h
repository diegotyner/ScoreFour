// protocol.h
#pragma once
#include <cstdint>
#include "types.h"

enum class RequestType : uint8_t { ValidateMove = 0, GetAIMove = 1 };

// BoardFull takes precedence over ScoredP1/ScoredP2.
// lines_completed is always populated, even when outcome == BoardFull.
enum class Outcome : uint8_t {
    Ok = 0,
    Invalid = 1,
    BoardFull = 2,
    ScoredP1 = 3,
    ScoredP2 = 4
};


struct EngineRequest {
    RequestType type;
    Board state;
    uint8_t next_player;
    uint8_t column;
    uint8_t search_depth;
};

struct EngineResponse {
    Outcome outcome;
    Board resulting_state;
    uint8_t column_played;
    uint8_t lines_completed;
};

constexpr std::size_t REQUEST_SIZE = 20;
constexpr std::size_t RESPONSE_SIZE = 19;

EngineRequest deserialize_request(const uint8_t* buf);
void serialize_response(const EngineResponse& resp, uint8_t* buf);
