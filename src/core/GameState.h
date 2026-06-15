#pragma once

#include "core/GameConfig.h"
#include "core/MoveTypes.h"
#include "core/Types.h"

#include <string>
#include <vector>

namespace mizhen {

struct PieceData {
    int id = 0;
    Camp camp = Camp::Player1;
    char letter = 'A';
    int digit = 0;
    int row = 0;
    int col = 0;
};

struct CellData {
    CellType type = CellType::Empty;
    char letter = 'A';
    int digit = 0;
    int pieceId = -1;
};

struct GameSnapshot {
    GameConfig config;
    std::vector<std::vector<CellData>> cells;
    std::vector<PieceData> pieces;
    int score1 = 0;
    int score2 = 0;
    int roundIndex = 1;
    Camp currentCamp = Camp::Player1;
    TurnPhase phase = TurnPhase::SelectDirection;
    int p1Skips = 0;
    int p2Skips = 0;
    int nextPieceId = 1;
    GameStatus status = GameStatus::Playing;
    std::string endReason;
    Camp winner = Camp::Player1;
    bool isDraw = false;
    std::string player1Name = "玩家";
    std::string player2Name = "对手";
};

}  // namespace mizhen
