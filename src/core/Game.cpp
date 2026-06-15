#include "core/Game.h"

#include "core/Code.h"
#include "core/GameState.h"
#include "io/ReplayLogger.h"

#include <algorithm>
#include <sstream>

namespace mizhen {

Game::Game(GameConfig config)
    : config_(config),
      board_(config.boardSize),
      player1_(config.player1Name, Camp::Player1),
      player2_(config.player2Name, Camp::Player2) {
    initBoard();
    turn_.beginRound(Camp::Player1);
}

void Game::initBoard() {
    if (config_.useFixedSeed) {
        board_.randomFillNeutral(config_.seed);
    } else {
        board_.randomFillNeutral();
    }
}

void Game::setReplayLogger(ReplayLogger* logger) {
    replay_ = logger;
}

Player& Game::mutablePlayer(Camp camp) {
    return camp == Camp::Player1 ? player1_ : player2_;
}

const Player& Game::player(Camp camp) const {
    return camp == Camp::Player1 ? player1_ : player2_;
}

std::vector<Player*> Game::allPlayers() {
    std::vector<Player*> list;
    list.push_back(&player1_);
    if (config_.mode != GameMode::Solo) {
        list.push_back(&player2_);
    }
    return list;
}

std::vector<const Player*> Game::allPlayers() const {
    std::vector<const Player*> list;
    list.push_back(&player1_);
    if (config_.mode != GameMode::Solo) {
        list.push_back(&player2_);
    }
    return list;
}

std::vector<Player*> Game::playersList() {
    return allPlayers();
}

std::vector<const Player*> Game::playersList() const {
    return allPlayers();
}

bool Game::selectInitialPiece(Camp camp, int row, int col) {
    if (status_ != GameStatus::Playing) return false;
    Player& pl = mutablePlayer(camp);
    const int need = initialPieceCount(config_.boardSize);
    if (static_cast<int>(pl.pieces().size()) >= need) return false;
    return pl.selectInitialPiece(board_, row, col, nextPieceId_++);
}

bool Game::isReadyToStart() const {
    const int need = initialPieceCount(config_.boardSize);
    if (static_cast<int>(player1_.pieces().size()) < need) return false;
    if (config_.mode != GameMode::Solo &&
        static_cast<int>(player2_.pieces().size()) < need) {
        return false;
    }
    return true;
}

bool Game::executeLinkedMove(Direction dir, bool allowMerge) {
    Camp camp = turn_.currentCamp();
    Player& pl = mutablePlayer(camp);
    auto players = playersList();

    std::vector<Piece*> ordered;
    for (Piece& piece : pl.pieces()) {
        ordered.push_back(&piece);
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Piece* a, const Piece* b) { return a->id() < b->id(); });

    bool anyMoved = false;
    for (Piece* piece : ordered) {
        SlideResult result = board_.trySlide(*piece, dir, allowMerge, camp, players);
        if (result.moved) anyMoved = true;
        if (result.merged) {
            handleMergeResult(camp, result);
            finishTurn(false);
            return true;
        }
    }

    movedThisTurn_ = movedThisTurn_ || anyMoved;

    if (allowMerge) {
        if (anyMoved) {
            turn_.setPhase(TurnPhase::BlankSliding);
            return true;
        }
        if (!pl.hasAnyMovable(board_, players)) {
            finishTurn(true);
            return true;
        }
        finishTurn(true);
        return true;
    }

    return anyMoved;
}

void Game::handleMergeResult(Camp camp, const SlideResult& result) {
    turn_.markMerged(result.mergedNeutral, result.capturedEnemy);
    if (result.mergedNeutral) {
        scores_.addMergeNeutral(camp);
    }
    if (result.capturedEnemy) {
        scores_.addCapture(camp);
        Player& opponent = mutablePlayer(camp == Camp::Player1 ? Camp::Player2 : Camp::Player1);
        if (!opponent.hasPieces()) {
            scores_.applyAnnihilationBonus(camp);
            setWinner(camp, "全歼对方所有棋子");
        }
    }
}

bool Game::executeDirection(Direction dir) {
    if (status_ != GameStatus::Playing) return false;

    movedThisTurn_ = false;
    const Camp camp = turn_.currentCamp();

    if (turn_.phase() == TurnPhase::SelectDirection) {
        const bool merged = executeLinkedMove(dir, true);
        if (replay_) replay_->logDirection(turn_.roundIndex(), camp, dir);
        return merged;
    }

    if (turn_.phase() == TurnPhase::BlankSliding) {
        const bool merged = executeLinkedMove(dir, false);
        if (replay_) replay_->logDirection(turn_.roundIndex(), camp, dir);
        return merged;
    }

    return false;
}

bool Game::stopBlankMove() {
    if (status_ != GameStatus::Playing) return false;
    if (turn_.phase() != TurnPhase::BlankSliding) return false;
    if (replay_) replay_->logBlankStop(turn_.roundIndex(), turn_.currentCamp());
    finishTurn(true);
    return true;
}

void Game::finishTurn(bool skipped) {
    Camp camp = turn_.currentCamp();
    Player& pl = mutablePlayer(camp);

    if (turn_.mergedThisRound()) {
        skipped = false;
    } else if (turn_.phase() == TurnPhase::BlankSliding || movedThisTurn_) {
        skipped = true;
    } else if (!pl.hasAnyMovable(board_, playersList())) {
        skipped = true;
    }

    if (turn_.capturesThisRound() > 0) {
        scores_.applyRoundBonuses(camp, turn_.capturesThisRound());
    }

    pl.recordSkip(skipped);
    if (!skipped) {
        pl.resetSkips();
    }

    turn_.finishRound(skipped);
    checkGameOver();

    if (status_ == GameStatus::Playing) {
        if (config_.mode == GameMode::Solo) {
            turn_.beginRound(Camp::Player1);
        } else {
            const Camp next = (camp == Camp::Player1) ? Camp::Player2 : Camp::Player1;
            turn_.beginRound(next);
        }
    }
    movedThisTurn_ = false;
}

void Game::setWinner(Camp winner, const std::string& reason, bool draw) {
    status_ = GameStatus::Finished;
    endInfo_.ended = true;
    endInfo_.reason = reason;
    endInfo_.winner = winner;
    endInfo_.isDraw = draw;
}

void Game::checkGameOver() {
    if (status_ == GameStatus::Finished) return;

    if (config_.mode != GameMode::Solo) {
        if (!player1_.hasPieces()) {
            setWinner(Camp::Player2, "玩家1所有棋子被吃掉");
            return;
        }
        if (!player2_.hasPieces()) {
            setWinner(Camp::Player1, "玩家2所有棋子被吃掉");
            return;
        }
    }

    if (player1_.consecutiveSkips() >= 2) {
        if (config_.mode == GameMode::Solo) {
            setWinner(Camp::Player1, "连续跳过 2 个回合", true);
        } else {
            setWinner(Camp::Player2, "玩家1连续跳过 2 个回合");
        }
        return;
    }

    if (config_.mode != GameMode::Solo && player2_.consecutiveSkips() >= 2) {
        setWinner(Camp::Player1, "玩家2连续跳过 2 个回合");
        return;
    }

    if (turn_.roundIndex() > config_.maxRounds) {
        if (scores_.score(Camp::Player1) > scores_.score(Camp::Player2)) {
            setWinner(Camp::Player1, "达到回合上限，分数领先");
        } else if (scores_.score(Camp::Player2) > scores_.score(Camp::Player1)) {
            setWinner(Camp::Player2, "达到回合上限，分数领先");
        } else {
            setWinner(Camp::Player1, "达到回合上限，双方同分", true);
        }
    }
}

std::string Game::movableDirectionsHint(Camp camp) const {
    const Player& pl = player(camp);
    auto players = playersList();
    const bool allowMerge = turn_.phase() == TurnPhase::SelectDirection;

    std::ostringstream oss;
    bool first = true;
    for (Direction dir :
         {Direction::Up, Direction::Down, Direction::Left, Direction::Right}) {
        for (const Piece& piece : pl.pieces()) {
            if (board_.canPieceMoveInDirection(piece, dir, allowMerge, camp, players)) {
                if (!first) oss << ' ';
                oss << directionName(dir) << '(';
                switch (dir) {
                    case Direction::Up:    oss << 'W'; break;
                    case Direction::Down:  oss << 'S'; break;
                    case Direction::Left:  oss << 'A'; break;
                    case Direction::Right: oss << 'D'; break;
                }
                oss << ')';
                first = false;
                break;
            }
        }
    }
    if (first) {
        return "当前无可用方向";
    }
    return oss.str();
}

bool Game::restoreFromSnapshot(const GameSnapshot& snap) {
    config_ = snap.config;
    board_.reset(snap.config.boardSize);
    player1_.setName(snap.player1Name);
    player2_.setName(snap.player2Name);
    player1_.clearPieces();
    player2_.clearPieces();
    nextPieceId_ = snap.nextPieceId;
    status_ = snap.status;
    endInfo_.ended = snap.status == GameStatus::Finished;
    endInfo_.reason = snap.endReason;
    endInfo_.winner = snap.winner;
    endInfo_.isDraw = snap.isDraw;

    scores_.setScores(snap.score1, snap.score2);
    turn_.restore(snap.currentCamp, snap.phase, snap.roundIndex);
    player1_.setConsecutiveSkips(snap.p1Skips);
    player2_.setConsecutiveSkips(snap.p2Skips);

    for (int r = 0; r < snap.config.boardSize; ++r) {
        for (int c = 0; c < snap.config.boardSize; ++c) {
            const CellData& data = snap.cells[r][c];
            if (data.type == CellType::Empty) {
                board_.setEmpty(r, c);
            } else if (data.type == CellType::NeutralCode) {
                board_.at(r, c).setNeutral(Code(data.letter, data.digit));
            } else {
                board_.at(r, c).setPiece(data.pieceId, Code(data.letter, data.digit));
            }
        }
    }

    for (const PieceData& data : snap.pieces) {
        Player& pl = mutablePlayer(data.camp);
        pl.addPiece(Piece(data.id, data.camp, Code(data.letter, data.digit), data.row, data.col));
    }
    return true;
}

std::string Game::statusText() const {
    std::ostringstream oss;
    oss << "回合 " << turn_.roundIndex() << "/" << config_.maxRounds;
    oss << " | " << player(turn_.currentCamp()).name() << " 行棋";
    oss << " | " << player(Camp::Player1).name() << ":" << scores_.score(Camp::Player1);
    if (config_.mode != GameMode::Solo) {
        oss << " | " << player(Camp::Player2).name() << ":" << scores_.score(Camp::Player2);
    }
    if (turn_.phase() == TurnPhase::BlankSliding) {
        oss << " | 空白格阶段(Q停止)";
    }
    return oss.str();
}

}  // namespace mizhen
