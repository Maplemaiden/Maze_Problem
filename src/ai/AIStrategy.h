#pragma once

#include "core/Game.h"
#include "core/GameConfig.h"
#include "core/MoveTypes.h"
#include "core/Types.h"

namespace mizhen {

class AIStrategy {
public:
    explicit AIStrategy(AIDifficulty difficulty = AIDifficulty::Normal);

    Direction chooseDirection(const Game& game, Camp camp) const;
    bool shouldStopBlank(const Game& game, Camp camp) const;

private:
    AIDifficulty difficulty_;

    int scoreDirection(const Game& game, Camp camp, Direction dir) const;
    int countMergePotential(const Game& game, Camp camp, Direction dir) const;
};

}  // namespace mizhen
