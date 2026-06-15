#pragma once

#include "core/Types.h"

namespace mizhen {

class ScoreBoard {
public:
    int score(Camp camp) const;
    void reset();

    void addMergeNeutral(Camp camp);
    void addCapture(Camp camp);
    void applyRoundBonuses(Camp camp, int capturesThisRound);
    void applyAnnihilationBonus(Camp camp);

    void setScores(int score1, int score2);

private:
    int scores_[2] = {0, 0};

    static int campIndex(Camp camp);
};

}  // namespace mizhen
