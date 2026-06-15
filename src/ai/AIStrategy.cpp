#include "ai/AIStrategy.h"

#include "core/Board.h"
#include "core/Cell.h"
#include "core/Code.h"
#include "core/MoveTypes.h"
#include "core/Piece.h"
#include "core/Player.h"

#include <algorithm>
#include <random>
#include <vector>

namespace mizhen {

AIStrategy::AIStrategy(AIDifficulty difficulty) : difficulty_(difficulty) {}

int AIStrategy::countMergePotential(const Game& game, Camp camp, Direction dir) const {
    const Board& board = game.board();
    const Player& self = game.player(camp);
    int potential = 0;
    const DirectionDelta delta = directionDelta(dir);

    for (const Piece& piece : self.pieces()) {
        int r = piece.row() + delta.dr;
        int c = piece.col() + delta.dc;
        if (!board.inBounds(r, c)) continue;

        const Cell& cell = board.at(r, c);
        if (cell.hasNeutralCode() && Code::canMerge(piece.code(), cell.code())) {
            potential += 3;
        }
        if (cell.hasPiece()) {
            Camp owner = Camp::Neutral;
            for (const Player* pl : game.allPlayers()) {
                if (pl->findPiece(cell.pieceId())) {
                    owner = pl->camp();
                    break;
                }
            }
            if (owner != camp && Code::canMerge(piece.code(), cell.code())) {
                potential += 5;
            }
        }
        if (cell.isEmpty()) potential += 1;
    }
    return potential;
}

int AIStrategy::scoreDirection(const Game& game, Camp camp, Direction dir) const {
    int score = countMergePotential(game, camp, dir);
    const Camp opponent = (camp == Camp::Player1) ? Camp::Player2 : Camp::Player1;
    score += game.scores().score(camp) - game.scores().score(opponent);
    score += static_cast<int>(game.player(camp).pieces().size()) * 2;
    return score;
}

Direction AIStrategy::chooseDirection(const Game& game, Camp camp) const {
    const std::vector<Direction> dirs = {Direction::Up, Direction::Down, Direction::Left,
                                         Direction::Right};

    if (difficulty_ == AIDifficulty::Easy) {
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> dist(0, 3);
        if (dist(rng) % 3 == 0) {
            return dirs[dist(rng)];
        }
    }

    Direction best = Direction::Up;
    int bestScore = -100000;
    for (Direction dir : dirs) {
        const int s = scoreDirection(game, camp, dir);
        if (s > bestScore) {
            bestScore = s;
            best = dir;
        }
    }
    return best;
}

bool AIStrategy::shouldStopBlank(const Game& game, Camp camp) const {
    if (difficulty_ == AIDifficulty::Easy) {
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> dist(0, 1);
        return dist(rng) == 1;
    }

    const std::vector<Direction> dirs = {Direction::Up, Direction::Down, Direction::Left,
                                         Direction::Right};
    int best = 0;
    for (Direction dir : dirs) {
        best = std::max(best, countMergePotential(game, camp, dir));
    }
    return best == 0;
}

}  // namespace mizhen
