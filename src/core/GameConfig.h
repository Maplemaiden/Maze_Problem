#pragma once

#include "core/MoveTypes.h"

#include <string>

namespace mizhen {

enum class AIDifficulty { Easy, Normal };

struct GameConfig {
    GameMode mode = GameMode::Solo;
    int boardSize = 5;
    int maxRounds = 50;
    int timeLimitSec = 0;
    unsigned seed = 0;
    bool useFixedSeed = false;
    AIDifficulty aiDifficulty = AIDifficulty::Normal;
    std::string player1Name = "玩家";
    std::string player2Name = "对手";
};

}  // namespace mizhen
