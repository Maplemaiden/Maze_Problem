#pragma once

#include "core/Board.h"
#include "core/GameConfig.h"
#include "core/GameState.h"
#include "core/MoveTypes.h"
#include "core/Player.h"
#include "core/ScoreBoard.h"
#include "core/TurnManager.h"

#include <string>
#include <vector>

namespace mizhen {

class ReplayLogger;

struct GameEndInfo {
    bool ended = false;
    std::string reason;
    Camp winner = Camp::Player1;
    bool isDraw = false;
};

class Game {
public:
    explicit Game(GameConfig config);

    const GameConfig& config() const { return config_; }
    GameStatus status() const { return status_; }
    const Board& board() const { return board_; }
    const ScoreBoard& scores() const { return scores_; }
    const TurnManager& turn() const { return turn_; }
    TurnPhase phase() const { return turn_.phase(); }
    Camp activeCamp() const { return turn_.currentCamp(); }
    const Player& player(Camp camp) const;
    const GameEndInfo& endInfo() const { return endInfo_; }

    std::vector<Player*> allPlayers();
    std::vector<const Player*> allPlayers() const;

    bool selectInitialPiece(Camp camp, int row, int col);
    bool isReadyToStart() const;

    bool executeDirection(Direction dir);
    bool stopBlankMove();

    void setReplayLogger(ReplayLogger* logger);
    bool restoreFromSnapshot(const GameSnapshot& snap);

    std::string statusText() const;
    std::string movableDirectionsHint(Camp camp) const;

private:
    GameConfig config_;
    GameStatus status_ = GameStatus::Playing;
    Board board_;
    Player player1_;
    Player player2_;
    ScoreBoard scores_;
    TurnManager turn_;
    GameEndInfo endInfo_;
    ReplayLogger* replay_ = nullptr;
    int nextPieceId_ = 1;
    bool movedThisTurn_ = false;

    Player& mutablePlayer(Camp camp);
    std::vector<Player*> playersList();
    std::vector<const Player*> playersList() const;

    void initBoard();
    bool executeLinkedMove(Direction dir, bool allowMerge);
    void handleMergeResult(Camp camp, const SlideResult& result);
    void finishTurn(bool skipped);
    void checkGameOver();
    void setWinner(Camp winner, const std::string& reason, bool draw = false);
};

}  // namespace mizhen
