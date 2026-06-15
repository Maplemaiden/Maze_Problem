#pragma once

#include "core/Game.h"

#include <string>
#include <vector>

namespace mizhen {

struct MatchRecord {
    std::string datetime;
    std::string mode;
    int boardSize = 0;
    std::string player1;
    std::string player2;
    int score1 = 0;
    int score2 = 0;
    std::string winner;
    int durationSec = 0;
    int rounds = 0;
};

class RecordManager {
public:
    static bool append(const Game& game, int durationSec, const std::string& path = "data/records.csv");
    static std::vector<MatchRecord> loadTop(int limit, const std::string& path = "data/records.csv");
    static void showLeaderboard(int limit = 10, const std::string& path = "data/records.csv");
};

}  // namespace mizhen
