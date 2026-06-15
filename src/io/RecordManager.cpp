#include "io/RecordManager.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace mizhen {

namespace {

std::string currentDateTime() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string modeName(GameMode mode) {
    switch (mode) {
        case GameMode::Solo: return "solo";
        case GameMode::PvP:  return "pvp";
        case GameMode::PvE:  return "pve";
    }
    return "solo";
}
std::string winnerName(const Game& game) {
    if (game.endInfo().isDraw) return "draw";
    return game.endInfo().winner == Camp::Player1 ? "1" : "2";
}

}  // namespace

bool RecordManager::append(const Game& game, int durationSec,
                           const std::string& path) {
    std::ofstream out(path, std::ios::app);
    if (!out.is_open()) return false;

    std::ifstream check(path);
    bool needHeader = !check.good() || check.peek() == std::ifstream::traits_type::eof();
    check.close();

    if (needHeader) {
        out << "datetime,mode,board_size,player1,player2,score1,score2,winner,duration_sec,rounds\n";
    }

    const std::string p2Name =
        game.config().mode == GameMode::PvE ? "AI" : game.player(Camp::Player2).name();

    out << currentDateTime() << ','
        << modeName(game.config().mode) << ','
        << game.config().boardSize << ','
        << game.player(Camp::Player1).name() << ','
        << p2Name << ','
        << game.scores().score(Camp::Player1) << ','
        << game.scores().score(Camp::Player2) << ','
        << winnerName(game) << ','
        << durationSec << ','
        << game.turn().roundIndex() << '\n';
    return true;
}

std::vector<MatchRecord> RecordManager::loadTop(int limit, const std::string& path) {
    std::vector<MatchRecord> records;
    std::ifstream in(path);
    if (!in.is_open()) return records;

    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string token;
        MatchRecord rec;
        std::vector<std::string> tokens;
        while (std::getline(iss, token, ',')) tokens.push_back(token);
        if (tokens.size() < 10) continue;
        rec.datetime = tokens[0];
        rec.mode = tokens[1];
        rec.boardSize = std::stoi(tokens[2]);
        rec.player1 = tokens[3];
        rec.player2 = tokens[4];
        rec.score1 = std::stoi(tokens[5]);
        rec.score2 = std::stoi(tokens[6]);
        rec.winner = tokens[7];
        rec.durationSec = std::stoi(tokens[8]);
        rec.rounds = std::stoi(tokens[9]);
        records.push_back(rec);
    }

    std::sort(records.begin(), records.end(),
              [](const MatchRecord& a, const MatchRecord& b) {
                  if (a.score1 != b.score1) return a.score1 > b.score1;
                  return a.datetime > b.datetime;
              });
    if (static_cast<int>(records.size()) > limit) {
        records.resize(limit);
    }
    return records;
}

void RecordManager::showLeaderboard(int limit, const std::string& path) {
    const auto records = loadTop(limit, path);
    std::cout << "\n===== 排行榜（按玩家1得分） =====\n";
    if (records.empty()) {
        std::cout << "暂无战绩记录。\n";
        return;
    }
    int rank = 1;
    for (const MatchRecord& rec : records) {
        std::cout << rank++ << ". " << rec.player1 << " | 模式:" << rec.mode
                  << " | 得分:" << rec.score1;
        if (rec.mode != "solo") {
            std::cout << " vs " << rec.score2;
        }
        std::cout << " | " << rec.datetime << '\n';
    }
}

}  // namespace mizhen
