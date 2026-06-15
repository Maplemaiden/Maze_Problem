#include "io/ConfigManager.h"

#include <fstream>
#include <sstream>

namespace mizhen {

namespace {

std::string trim(const std::string& s) {
    const auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    const auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

}  // namespace

GameConfig ConfigManager::load(const std::string& path) {
    GameConfig config;
    std::ifstream in(path);
    if (!in.is_open()) return config;

    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        const auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        const std::string key = trim(line.substr(0, pos));
        const std::string value = trim(line.substr(pos + 1));

        if (key == "default_board_size") config.boardSize = std::stoi(value);
        else if (key == "max_rounds") config.maxRounds = std::stoi(value);
        else if (key == "time_limit_sec") config.timeLimitSec = std::stoi(value);
        else if (key == "ai_difficulty") {
            config.aiDifficulty =
                (value == "easy") ? AIDifficulty::Easy : AIDifficulty::Normal;
        }
    }
    return config;
}

bool ConfigManager::save(const GameConfig& config, const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) return false;

    out << "# 密阵突围全局配置\n";
    out << "default_board_size=" << config.boardSize << '\n';
    out << "max_rounds=" << config.maxRounds << '\n';
    out << "time_limit_sec=" << config.timeLimitSec << '\n';
    out << "ai_difficulty="
        << (config.aiDifficulty == AIDifficulty::Easy ? "easy" : "normal") << '\n';
    return true;
}

}  // namespace mizhen
