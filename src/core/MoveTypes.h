#pragma once

#include "core/Types.h"

namespace mizhen {

enum class GameMode { Solo, PvP, PvE };

enum class GameStatus { Playing, Finished };

enum class TurnPhase { SelectDirection, BlankSliding, RoundEnd };

struct SlideResult {
    bool moved = false;
    bool merged = false;
    bool mergedNeutral = false;
    bool capturedEnemy = false;
    int capturedPieceId = -1;
    bool endedOnBlank = false;
};

struct DirectionDelta {
    int dr = 0;
    int dc = 0;
};

inline DirectionDelta directionDelta(Direction dir) {
    switch (dir) {
        case Direction::Up:    return {-1, 0};
        case Direction::Down:  return {1, 0};
        case Direction::Left:  return {0, -1};
        case Direction::Right: return {0, 1};
    }
    return {0, 0};
}

inline const char* directionName(Direction dir) {
    switch (dir) {
        case Direction::Up:    return "上";
        case Direction::Down:  return "下";
        case Direction::Left:  return "左";
        case Direction::Right: return "右";
    }
    return "?";
}

inline bool parseDirection(char ch, Direction& out) {
    switch (ch) {
        case 'w':
        case 'W':
        case '8':
            out = Direction::Up;
            return true;
        case 's':
        case 'S':
        case '2':
            out = Direction::Down;
            return true;
        case 'a':
        case 'A':
        case '4':
            out = Direction::Left;
            return true;
        case 'd':
        case 'D':
        case '6':
            out = Direction::Right;
            return true;
        default:
            return false;
    }
}

}  // namespace mizhen
